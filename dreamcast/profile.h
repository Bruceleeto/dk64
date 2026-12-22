/* The Dreamcast's on-screen profiler (dreamcast/profile.c: SWROTS-PC's rewrite/gfx/dc profiler, in C). Both triggers
 * and Y cycle it: full, the frame rate alone, off. A zone or counter is made the first time its name is used:
 *   u32 p = PROF_ENTER(Name);   what follows is Name's time, until PROF_LEAVE(p) (or another zone opens inside)
 *   PROF_LEAVE(p);              back to the zone that was
 *   PROF_COUNT(Name, n);        adds n to Name this frame (shown as its average a frame)
 *   PROF_VALUE(Name, v);        Name is v (shown as last set)
 * Zone times are exclusive and cover the whole frame (one scene to the next), so they add up to it; what no zone
 * claims is the thread that was running (linux/reimpl.c gives each game thread its own zone and switches it with the
 * thread). Each zone also shows its worst frame and how often it was entered a frame. The clock is read only while the
 * overlay is on. Nothing off the Dreamcast: the game's C gets DREAMCAST, the port's __DREAMCAST__. */
#ifndef PORT_PROFILE_H
#define PORT_PROFILE_H

#if defined(__DREAMCAST__) || defined(DREAMCAST)
#define PROF_ZONES 64
#define PROF_COUNTERS 48
unsigned profZone(const char *name);
unsigned profCounter(const char *name, int value);
unsigned profEnter(unsigned zone); /* returns the zone that was current */
extern int gProfCounts[PROF_COUNTERS];
extern unsigned gProfZoneCalls[PROF_ZONES];

#define PROF_ENTER(name)                                                                                               \
    ({                                                                                                                 \
        static unsigned id_;                                                                                           \
        if (id_ == 0) {                                                                                                \
            id_ = profZone(#name);                                                                                     \
        }                                                                                                              \
        gProfZoneCalls[id_]++;                                                                                         \
        profEnter(id_);                                                                                                \
    })
#define PROF_LEAVE(prev) ((void)profEnter(prev))
#define PROF_COUNT(name, n)                                                                                            \
    do {                                                                                                               \
        static int c_ = -1;                                                                                            \
        if (c_ < 0) {                                                                                                  \
            c_ = (int)profCounter(#name, 0);                                                                           \
        }                                                                                                              \
        gProfCounts[c_] += (int)(n);                                                                                   \
    } while (0)
#define PROF_VALUE(name, v)                                                                                            \
    do {                                                                                                               \
        static int c_ = -1;                                                                                            \
        if (c_ < 0) {                                                                                                  \
            c_ = (int)profCounter(#name, 1);                                                                           \
        }                                                                                                              \
        gProfCounts[c_] = (int)(v);                                                                                    \
    } while (0)

/* dreamcast/profile.c: the frame ends (its lists sent: the overlay's go last, in the translucent list); the pad */
void profEndFrame(void);
void profOverlayInit(void);
int profOverlayVisible(void);
void profOverlayDraw(void); /* inside the open translucent list */
int profOverlayPad(int ltrig, int rtrig, int y); /* once a poll: 1 while the combination is held (the game doesn't get it) */
#else
#define profEndFrame() ((void)0)
#define profOverlayInit() ((void)0)
#define profOverlayVisible() 0
#define profOverlayDraw() ((void)0)
#define profOverlayPad(l, r, y) 0
#define PROF_ENTER(name) 0u
#define PROF_LEAVE(prev) ((void)(prev))
#define PROF_COUNT(name, n) ((void)0)
#define PROF_VALUE(name, v) ((void)0)
#endif

#endif
