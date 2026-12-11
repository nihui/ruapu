#include <assert.h>
#include <stdio.h>
#include <string.h>

static const char* fixture;

static FILE* open_cpuinfo(const char* path, const char* mode)
{
    assert(strcmp(path, "/proc/cpuinfo") == 0 && strcmp(mode, "r") == 0);
    if (!fixture)
        return NULL;
    FILE* f = tmpfile();
    assert(f);
    fputs(fixture, f);
    rewind(f);
    return f;
}

#define fopen open_cpuinfo
#define RUAPU_IMPLEMENTATION
#include "../ruapu.h"
#undef fopen

int main(void)
{
    const char* names[] = { "orbis32", "orbis64", "orfpx32", "orfpx64", "orvdx64" };
    char line[64];
    for (int i = 0; i < 5; i++)
    {
        snprintf(line, sizeof(line), "features\t\t: %s \n", names[i]);
        fixture = line;
        ruapu_init();
        assert(ruapu_supports(names[i]));
        assert(strcmp(ruapu_rua()[0], names[i]) == 0 && !ruapu_rua()[1]);
    }

    fixture = "features: orfpx32 orbis32 orbis64x\nfeatures: orbis64 orbis32\n";
    ruapu_init();
    assert(ruapu_supports("orbis32") && !ruapu_rua()[1]);

    fixture = "cpu: orbis32\n";
    ruapu_init();
    assert(!ruapu_rua()[0]);
    fixture = NULL;
    ruapu_init();
    assert(!ruapu_rua()[0]);
    return 0;
}
