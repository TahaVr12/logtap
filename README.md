# logtap
Logtap is a Header-only C++ library for logging to files for stuff.

# Example Usage:

```
#include "logtap.h"

int main()
{
    std::ofstream file = logtap::createFile("log");
    logtap::Log(file, "i loggings");
    logtap::LogWarning(file, "im warning you be careful");
    logtap::LogError(file, "oh shi error");
    file.close();
    return 0;
}

```
