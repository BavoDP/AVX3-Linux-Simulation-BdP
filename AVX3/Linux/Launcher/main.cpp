#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <csignal>
#include <unistd.h>
#include <sys/wait.h>
#include <algorithm>

struct ManagedProcess {
    pid_t pid;
    std::string command;
};

std::vector<ManagedProcess> processes;

// Split string by spaces into tokens
std::vector<std::string> tokenize(const std::string& input) {
    std::istringstream iss(input);
    std::vector<std::string> tokens;
    std::string word;
    while (iss >> word) {
        tokens.push_back(word);
    }
    return tokens;
}

// Reap finished background processes so they don't become zombies
void cleanupFinishedProcesses() {
    int status;
    pid_t pid;
    // WNOHANG ensures waitpid returns immediately if no child has exited
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        auto it = std::find_if(processes.begin(), processes.end(),
                               [pid](const ManagedProcess& p) { return p.pid == pid; });
        if (it != processes.end()) {
            std::cout << "\n[Process " << pid << " (" << it->command << ") exited]\n> " << std::flush;
            processes.erase(it);
        }
    }
}

// Spawn a new executable
void spawnProcess(const std::vector<std::string>& args) {
    if (args.empty()) return;

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
    } else if (pid == 0) {
        // --- CHILD PROCESS ---
        // Convert std::vector<std::string> to char* array for execvp
        std::vector<char*> c_args;
        for (const auto& arg : args) {
            c_args.push_back(const_cast<char*>(arg.c_str()));
        }
        c_args.push_back(nullptr); // execvp requires a null-terminated array

        // Replace child process image with the target executable
        execvp(c_args[0], c_args.data());

        // execvp only returns if an error occurred
        perror("execvp failed");
        _exit(1); 
    } else {
        // --- PARENT PROCESS ---
        processes.push_back({pid, args[0]});
        std::cout << "Spawned '" << args[0] << "' with PID: " << pid << "\n";
    }
}

// Terminate a managed process
void stopProcess(pid_t pid) {
    auto it = std::find_if(processes.begin(), processes.end(),
                           [pid](const ManagedProcess& p) { return p.pid == pid; });

    if (it == processes.end()) {
        std::cout << "PID " << pid << " is not managed by this app.\n";
        return;
    }

    // Send SIGTERM for graceful shutdown (use SIGKILL to force)
    if (kill(pid, SIGTERM) == 0) {
        std::cout << "Sent SIGTERM to PID " << pid << "\n";
    } else {
        perror("kill failed");
    }
}

int main() {
    std::string line;
    std::cout << "C++ Process Manager. Commands: run <cmd> [args], list, kill <pid>, exit\n";

    while (true) {
        cleanupFinishedProcesses();
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;

        cleanupFinishedProcesses();
        auto tokens = tokenize(line);
        if (tokens.empty()) continue;

        const std::string& action = tokens[0];

        if (action == "run" && tokens.size() > 1) {
            std::vector<std::string> cmdArgs(tokens.begin() + 1, tokens.end());
            spawnProcess(cmdArgs);
        } 
        else if (action == "list") {
            if (processes.empty()) {
                std::cout << "No active processes.\n";
            } else {
                for (const auto& p : processes) {
                    std::cout << "PID: " << p.pid << "\tCMD: " << p.command << "\n";
                }
            }
        } 
        else if (action == "kill" && tokens.size() == 2) {
            try {
                pid_t pid = std::stoi(tokens[1]);
                stopProcess(pid);
            } catch (...) {
                std::cout << "Invalid PID.\n";
            }
        } 
        else if (action == "exit") {
            // Clean up remaining children before quitting
            for (const auto& p : processes) {
                kill(p.pid, SIGTERM);
            }
            break;
        } 
        else {
            std::cout << "Unknown command. Try: run <cmd>, list, kill <pid>, exit\n";
        }
    }

    return 0;
}
