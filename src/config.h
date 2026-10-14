#define VERSION "0.0.1"
#define DEBUG_BUILD 0
#define RELEASE_BUILD 1
#ifdef DEBUG
#define BUILD DEBUG_BUILD
#elif RELEASE
#define BUILD RELEASE_BUILD
#endif

