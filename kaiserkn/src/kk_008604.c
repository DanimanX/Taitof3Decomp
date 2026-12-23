/* ROM 0x008604: test menu: stop the music and ask "INITIALIZE ... YES / NO" (menu at 0x008628), read the settings again.
 * DATA 0x008628-0x00864D: menu read by 0x009264 */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x009424: leave a menu item: drop its frame, then clear the box (0x00942A) */
static int sub_009424(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] = r->a[6];                                               /* 0x009424 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]);                                      /* 0x009426 movem.l (a7)+, d2-d7/a0-a2 */
    r->a[7] += 4u;
    r->d[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[5] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    { uint32_t ret = rd32(m, r->a[7]); if (Kk_00942A(m, r) < 0) return -1; r->pc = ret; }
    return 0;
}

int Kk_008604(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00860Eu: goto L_00860E;          /* back from the menu */
    case 0x00861Eu: goto L_00861E;          /* back from the menu */
    default: break;
    }
    push_word(m, r, rd16(m, r->a[5] + 0x27DCu));                     /* 0x008604 move.w $27dc(a5), -(a7) */
    push_long(m, r, 0x00860Eu);                                      /* 0x008608 jsr $96ed4.l */
    r->pc = 0x096ED4u;
    return 0;
L_00860E:
    r->a[7] += 2u;                                                   /* 0x00860E addq.l #$2, a7 */
    r->a[0] = 0x61C63Eu;                                             /* 0x008610 lea.l $61c63e.l, a0 */
    r->a[1] = 0x008628u;                                             /* 0x008616 lea.l $8628(pc), a1 */
    CALL(Kk_009264, 0x009264u, 0x00861Eu);                           /* 0x00861A jsr $9264(pc) */
L_00861E:
    CALL(Kk_00C0FE, 0x00C0FEu, 0x008624u);                           /* 0x00861E jsr $c0fe.l */
    r->pc = 0x009424u; return sub_009424(m, r);                       /* 0x008624 jmp $9424(pc) */
}
