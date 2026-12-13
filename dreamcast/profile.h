/* Zone timing for linux/main.c. The renderer (dreamcast/gfx.c) shows the frame rate itself; these cost nothing. */
#ifndef PORT_PROFILE_H
#define PORT_PROFILE_H

#define PROF_ENTER(name) 0u
#define PROF_LEAVE(prev) ((void)(prev))
#define PROF_COUNT(name, n) ((void)0)
#define PROF_VALUE(name, v) ((void)0)

#endif
