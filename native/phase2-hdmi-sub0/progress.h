#pragma once
#include <cerrno>
#include <cstdio>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include "../phase2-hdmi-picture/launch-clock.h"

namespace inset {
// One private, temporary file per trial build. Only the main thread writes.
class Progress {
    int fd = -1;
    long long start = 0;
    unsigned bytes = 0;
public:
    bool begin(const char* directory) {
        if (mkdir(directory, 0700) && errno != EEXIST) return false;
        const int parent = open(directory, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
        if (parent < 0) return false;
        struct stat st{};
#ifdef SUB0_PICTURE
        constexpr auto file = "picture-lab.log";
#elif defined(SUB0_RESOURCE)
        constexpr auto file = "resource-0.1.5.log";
#elif defined(SUB0_REGISTRATION)
        constexpr auto file = "registration-0.1.4.log";
#else
        constexpr auto file = "readiness-0.1.2.log";
#endif
        if (!fstat(parent, &st) && st.st_uid == geteuid() && (st.st_mode & 07777) == 0700)
            fd = openat(parent, file, O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC | O_NOFOLLOW, 0600);
        close(parent);
        start = hdmi::boottimeMs();
        return fd >= 0 && start >= 0;
    }
    // No stdio buffering or signal handler needed for a process killed by SIGALRM.
    bool mark(const char* stage, int code = 0) {
        if (fd < 0) return true; // Host fixtures can omit the trial file.
        char line[64];
        const int n = std::snprintf(line, sizeof(line), "%lld %s %d\n", hdmi::boottimeMs()-start, stage, code);
        if (n <= 0 || size_t(n) >= sizeof(line) || bytes + n > 2048) return false;
        bytes += n;
        return write(fd, line, n) == n;
    }
    ~Progress() { if (fd >= 0) close(fd); }
};
}
