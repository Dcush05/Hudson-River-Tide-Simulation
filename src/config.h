#define VERSION "0.0.2"
//	VERSION 0.0.2 NOTES:
//		-Optimizations
//		-Steps towards cross-platform compatibility
//		-Language localization
//		-Fixed UI position in window offset
#define DEBUG_BUILD 0
#define RELEASE_BUILD 1
#ifdef DEBUG
#define BUILD DEBUG_BUILD
#elif RELEASE
#define BUILD RELEASE_BUILD
#endif

