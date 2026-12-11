/// A simple event based dispatcher done using the Reactor pattern.
///
/// The Reactor pattern works by managing many event handlers.  One
/// main loop waits for any events then dispatches the event to the
/// handler.  This leads to an efficient, thread free implementation
/// that scales quite well.
///

// Includes
#include "HamRTime/Diagnostics/Debug.h"
#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#ifdef USE_POLL
#include <poll.h>
#else
#include <sys/epoll.h>
#endif

#include <cerrno>
#include <cstdint>
#include <cstring>
#include <functional>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

enum Event : uint32_t {
    kRead = 1u << 0,
    kWrite = 1u << 1,
    kError = 1u << 2,
};

using Callback = std::function<void(uint32_t)>;

void set_nonblocking(int fd) {
    int flags = ::fcntl(fd, F_GETFL, 0);
    if (flags == -1 || ::fcntl(fd, F_SETFL, flags | O_NONBLOCK) == -1) {
        throw std::runtime_error(std::string("fcntl: ") + std::strerror(errno));
    }
}


// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

namespace HamJet {
namespace RTE {
namespace Blocking
{
    class Reactor {
    public:
        Reactor() {
#ifndef USE_POLL
            epfd_ = ::epoll_create1(EPOLL_CLOEXEC);
            if (epfd_ == -1) {
                throw std::runtime_error(std::string("epoll_create1: ") + std::strerror(errno));
            }
#endif
        }

        ~Reactor() {
            for (auto& [fd, _] : entries_) ::close(fd);
#ifndef USE_POLL
            if (epfd_ != -1) ::close(epfd_);
#endif
        }

        Reactor(const Reactor&) = delete;
        Reactor& operator=(const Reactor&) = delete;

        void add(int fd, uint32_t events, Callback cb) {
            entries_[fd] = Entry{ events, std::move(cb), false };
#ifndef USE_POLL
            epoll_event ev{};
            ev.events = to_epoll(events);
            ev.data.fd = fd;
            if (::epoll_ctl(epfd_, EPOLL_CTL_ADD, fd, &ev) == -1) {
                entries_.erase(fd);
                throw std::runtime_error(std::string("epoll_ctl ADD: ") + std::strerror(errno));
            }
#endif
        }

        void modify(int fd, uint32_t events) {
            auto it = entries_.find(fd);
            if (it == entries_.end() || it->second.closing) return;
            it->second.events = events;
#ifndef USE_POLL
            epoll_event ev{};
            ev.events = to_epoll(events);
            ev.data.fd = fd;
            if (::epoll_ctl(epfd_, EPOLL_CTL_MOD, fd, &ev) == -1) {
                throw std::runtime_error(std::string("epoll_ctl MOD: ") + std::strerror(errno));
            }
#endif
        }

        // Safe to call from inside a callback.
        void remove(int fd) {
            auto it = entries_.find(fd);
            if (it == entries_.end() || it->second.closing) return;
            it->second.closing = true;
#ifndef USE_POLL
            ::epoll_ctl(epfd_, EPOLL_CTL_DEL, fd, nullptr);
#endif
            pending_close_.push_back(fd);
        }

        void run() {
            while (running_) {
                step(1000);
                flush_closed();
            }
        }

        void stop() { running_ = false; }

    private:
        struct Entry {
            uint32_t events = 0;
            Callback cb;
            bool closing = false;
        };

#ifdef USE_POLL
        static short to_poll(uint32_t e) {
            short out = 0;
            if (e & kRead) out |= POLLIN;
            if (e & kWrite) out |= POLLOUT;
            return out;
        }

        static uint32_t from_poll(short r) {
            uint32_t out = 0;
            if (r & (POLLIN | POLLHUP)) out |= kRead;
            if (r & POLLOUT) out |= kWrite;
            if (r & (POLLERR | POLLNVAL)) out |= kError;
            return out;
        }

        void step(int timeout_ms) {
            std::vector<pollfd> fds;
            fds.reserve(entries_.size());
            for (const auto& [fd, entry] : entries_) {
                if (!entry.closing) fds.push_back(pollfd{ fd, to_poll(entry.events), 0 });
            }
            int n = ::poll(fds.data(), fds.size(), timeout_ms);
            if (n <= 0) return;

            for (const auto& pfd : fds) {
                if (pfd.revents == 0) continue;
                dispatch(pfd.fd, from_poll(pfd.revents));
            }
        }
#else
        static uint32_t to_epoll(uint32_t e) {
            uint32_t out = 0;
            if (e & kRead) out |= EPOLLIN;
            if (e & kWrite) out |= EPOLLOUT;
            return out;
        }

        static uint32_t from_epoll(uint32_t r) {
            uint32_t out = 0;
            if (r & (EPOLLIN | EPOLLHUP | EPOLLRDHUP)) out |= kRead;
            if (r & EPOLLOUT) out |= kWrite;
            if (r & EPOLLERR) out |= kError;
            return out;
        }

        void step(int timeout_ms) {
            epoll_event ready[64];
            int n = ::epoll_wait(epfd_, ready, 64, timeout_ms);
            if (n <= 0) return;

            for (int i = 0; i < n; ++i) {
                dispatch(ready[i].data.fd, from_epoll(ready[i].events));
            }
        }

        int epfd_ = -1;
#endif

        void dispatch(int fd, uint32_t mask) {
            auto it = entries_.find(fd);
            if (it == entries_.end() || it->second.closing) return;
            Callback cb = it->second.cb;  // copy in case map mutates
            cb(mask);
        }

        void flush_closed() {
            for (int fd : pending_close_) {
                entries_.erase(fd);
                ::close(fd);
            }
            pending_close_.clear();
        }

        bool running_ = true;
        std::unordered_map<int, Entry> entries_;
        std::vector<int> pending_close_;
    };

    struct Connection {
        int fd;
        std::string outbuf;
    };

    int make_listener(uint16_t port) {
        int fd = ::socket(AF_INET, SOCK_STREAM, 0);
        if (fd == -1) throw std::runtime_error("socket failed");

        int opt = 1;
        ::setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
        set_nonblocking(fd);

        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_addr.s_addr = htonl(INADDR_ANY);
        addr.sin_port = htons(port);

        if (::bind(fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == -1 ||
            ::listen(fd, SOMAXCONN) == -1) {
            ::close(fd);
            throw std::runtime_error(std::string("bind/listen: ") + std::strerror(errno));
        }
        return fd;
    }

    void attach_client(Reactor& reactor, int client_fd) {
        auto conn = std::make_shared<Connection>(Connection{ client_fd,{} });
        reactor.add(client_fd, kRead, [&reactor, conn](uint32_t ev) {
            if (ev & kError) {
                reactor.remove(conn->fd);
                return;
            }

            if (ev & kRead) {
                char buf[4096];
                while (true) {
                    ssize_t n = ::read(conn->fd, buf, sizeof(buf));
                    if (n > 0) {
                        conn->outbuf.append(buf, static_cast<size_t>(n));
                    }
                    else if (n == 0) {
                        reactor.remove(conn->fd);
                        return;
                    }
                    else if (errno == EAGAIN || errno == EWOULDBLOCK) {
                        break;
                    }
                    else if (errno == EINTR) {
                        continue;
                    }
                    else {
                        reactor.remove(conn->fd);
                        return;
                    }
                }
            }

            if (!conn->outbuf.empty()) {
                ssize_t n = ::write(conn->fd, conn->outbuf.data(), conn->outbuf.size());
                if (n > 0) {
                    conn->outbuf.erase(0, static_cast<size_t>(n));
                }
                else if (n == -1 && errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR) {
                    reactor.remove(conn->fd);
                    return;
                }
            }

            uint32_t want = kRead | (conn->outbuf.empty() ? 0u : kWrite);
            reactor.modify(conn->fd, want);
            });
    }
}
}
}
