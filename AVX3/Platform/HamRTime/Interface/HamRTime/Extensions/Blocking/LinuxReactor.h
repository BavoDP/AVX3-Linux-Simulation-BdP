/// A simple event based dispatcher done using the Reactor pattern.
///
/// The Reactor pattern works by managing many event handlers.  One
/// main loop waits for any events then dispatches the event to the
/// handler.  This leads to an efficient, thread free implementation
/// that scales quite well.
///

#pragma once

// Includes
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


// Defines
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


// Types

namespace HamJet {
namespace RTE {
namespace Blocking
{
    /// A single threaded reactor that handles a set of groups and pipes.
    /// The reactor manages all of the groups and connects and dispatches
    /// as appropriate.
    ///
    class Reactor {
    public:
        Reactor();

        ~Reactor();

        Reactor(const Reactor&) = delete;
        Reactor& operator=(const Reactor&) = delete;


        void add(int fd, uint32_t events, Callback cb);

        void modify(int fd, uint32_t events);

        // Safe to call from inside a callback.
        void remove(int fd);

        void run();

        void stop();

    private:
        struct Entry {
            uint32_t events = 0;
            Callback cb;
            bool closing = false;
        };

#ifdef USE_POLL
        static short to_poll(uint32_t e);

        static uint32_t from_poll(short r);

        void step(int timeout_ms);
#else
        static uint32_t to_epoll(uint32_t e);

        static uint32_t from_epoll(uint32_t r);

        void step(int timeout_ms);

        int epfd_ = -1;
#endif

        void dispatch(int fd, uint32_t mask);

        void flush_closed();

        bool running_ = true;
        std::unordered_map<int, Entry> entries_;
        std::vector<int> pending_close_;
    };
}
}
}
// namespace HamJet::RTE::Blocking


// Global data

// Macros

// Functions
