#include "includes/Hooks.h"
#include <plugin.h>

using namespace plugin;

class Home {
  public:
    Home() {
#ifdef GTA3
        Hooks::MessageHooksIII();
#elif defined(GTAVC)
        Hooks::MessageHooksVC();
#else
        Hooks::MessageHooksSA();
#endif
    }
} home;
