#pragma once
#include "session.h"
#include <cerrno>
#include <csignal>
#include <fcntl.h>
#include <sys/prctl.h>
#include <sys/wait.h>
#include <unistd.h>

namespace inset {
// Unpackaged lab only. No shell, elevated helper, files or caller-supplied
// input. A fresh private pipe per attempt prevents reuse of an old trace.
class SubscriptionMonitor {
    int input = -1;
    pid_t child = -1;
public:
    SubscriptionMonitor() = default;
    SubscriptionMonitor(const SubscriptionMonitor&) = delete;
    SubscriptionMonitor& operator=(const SubscriptionMonitor&) = delete;
    ~SubscriptionMonitor() { stop(); }

    bool start() {
        int fds[2];
        if (input >= 0 || child > 0 || geteuid() == 0 || pipe2(fds, O_CLOEXEC)) return false;
        input = fds[0];
        if (input <= STDERR_FILENO) { close(fds[1]); return false; }
        const auto parent = getpid();
        child = fork();
        if (!child) {
            if (prctl(PR_SET_PDEATHSIG, SIGKILL) || getppid() != parent ||
                prctl(PR_SET_NO_NEW_PRIVS, 1, 0, 0, 0)) _exit(1);
            close(input);
            const int sink = open("/dev/null", O_RDWR);
            if (sink < 0 || dup2(fds[1], STDOUT_FILENO) < 0 ||
                dup2(sink, STDIN_FILENO) < 0 || dup2(sink, STDERR_FILENO) < 0) _exit(1);
            close(sink);
            alarm(3);
            execl("/usr/bin/ls-monitor", "ls-monitor", "--filter=com.webos.media", "--json",
                  static_cast<char*>(nullptr));
            _exit(1);
        }
        close(fds[1]);
        return child > 0 && fcntl(input, F_SETFL, O_NONBLOCK) == 0;
    }

    bool collect(std::string& trace) {
        char bytes[4096];
        while (trace.size() <= traceLimit) {
            const auto n = read(input, bytes, sizeof(bytes));
            if (n < 0 && errno == EAGAIN) return true;
            if (n <= 0 || static_cast<size_t>(n) > traceLimit - trace.size()) return false;
            trace.append(bytes, n);
        }
        return false;
    }

    bool stop() {
        int status = 0;
        bool clean = false;
        if (child > 0) {
            pid_t done;
            do { done = waitpid(child, &status, WNOHANG); } while (done < 0 && errno == EINTR);
            if (!done && !kill(child, SIGKILL)) {
                do { done = waitpid(child, &status, 0); } while (done < 0 && errno == EINTR);
                clean = done == child && WIFSIGNALED(status) && WTERMSIG(status) == SIGKILL;
            }
            child = -1;
        }
        if (input >= 0) { close(input); input = -1; }
        return clean;
    }
};
}
