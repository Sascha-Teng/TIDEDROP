#include <mach-o/dyld.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <limits.h>
#include <stdint.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
int main(void) {
    char path[PATH_MAX], resolved[PATH_MAX], game[PATH_MAX];
    uint32_t len = sizeof path;
    if (_NSGetExecutablePath(path, &len) || !realpath(path, resolved)) return 1;
    char *slash = strrchr(resolved, '/');
    if (!slash) return 1;
    *slash = 0;
    int n = snprintf(game, sizeof game, "%s/tidedrop", resolved);
    if (n < 0 || (size_t)n >= sizeof game) return 1;
    const char *home = getenv("HOME");
    if (!home || chdir(home)) return 1;
    const char *dirs[] = {"Library", "Application Support", "TIDEDROP-Blue"};
    for (size_t i = 0; i < sizeof dirs / sizeof *dirs; ++i) {
        if ((mkdir(dirs[i], 0700) && errno != EEXIST) || chdir(dirs[i])) {
            perror(dirs[i]); return 1;
        }
    }
    execl(game, game, (char *)NULL);
    perror(game);
    return 1;
}
