/* ROM 0x003834: entry of the "mode" driver that runs one frame of the active
 * mode. It rebuilds the 0x40-slot object table at 0x403090 / the index list at
 * 0x402F90 (0x0038D4 clear, 0x00391E relink), resets the stage working area
 * (0x14F1F0), and then ticks the object chain and the background scrollers
 * before yielding with TRAP #5 and branching back to 0x3842 for the next frame.
 *
 * The capture (elvactr/work/recipes/003834.env) is an ABORT pair from this
 * entry to the first TRAP #5 at 0x3842: 0x0038D4 wipes 0x403090..0x406A90 and
 * 0x00391E writes the 0x40 pointers of the free/object list, so the translation
 * below covers the whole captured window. Everything from the object tick loop
 * at 0x384A on (callees 0x0038AA/0x0039F0/0x14F28E/0x150754/0x1557AA and the
 * jsr (a6) object dispatch) runs only after the trap resumes the task on a
 * later frame and is not part of this pair. */
#include "ea_auto.h"

/* 0x0038D4: clear the object manager. A5-0x60F0 = object count, A5-0x60EE =
 * free-list head, A5-0x60E6/0x60E2 = active-list head/tail, and the whole
 * 0x40 * 0xE8 object array at 0x403090. */
static void h_38D4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00403090u;
    uint32_t d0;
    int i;

    wr16(m, a5 - 0x60F0u, 0u);                     /* 0x0038D4 clr.w */
    wr32(m, a5 - 0x60EEu, 0u);                     /* 0x0038D8 clr.l */
    d0 = (r->d[0] & 0xFFFF0000u) | 0x0E7Fu;        /* 0x0038E2 move.w #$e7f,d0 */
    for (i = 0; i < 0x0E80; i++) {                 /* 0x0038E8 dbra d0 */
        wr32(m, a0, 0u);                           /* move.l d1,(a0)+ (d1 = 0) */
        a0 += 4u;
    }
    wr32(m, a5 - 0x60E6u, 0u);                     /* 0x0038EE clr.l */
    wr32(m, a5 - 0x60E2u, 0u);                     /* 0x0038F2 clr.l */

    r->d[0] = (d0 & 0xFFFF0000u) | 0xFFFFu;        /* dbra d0 leaves -1 */
    r->d[1] = 0u;                                  /* 0x0038E6 moveq #$0,d1 */
    r->a[0] = a0;                                  /* 0x406A90 */
    r->a[7] += 4u;                                 /* 0x0038F6 rts */
}

/* 0x00391E: point the free-list head at 0x402F90 and fill the 0x40-entry slot
 * index there with 0x403090 + i*0xE8. */
static void h_391E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00403090u;
    uint32_t a1 = 0x00402F90u;
    int i;

    wr32(m, a5 - 0x60EEu, a1);                     /* 0x00392A move.l a1,-$60ee(a5) */
    for (i = 0; i < 0x40; i++) {                   /* 0x003930 dbra d0 */
        wr32(m, a1, a0);                           /* move.l a0,(a1)+ */
        a1 += 4u;
        a0 += 0xE8u;                               /* 0x003932 lea $e8(a0),a0 */
    }

    r->d[0] = 0x0000FFFFu;                         /* 0x00392E moveq #$3f + dbra */
    r->a[0] = a0;                                  /* 0x406A90 */
    r->a[1] = a1;                                  /* 0x403090 */
    r->a[7] += 4u;                                 /* 0x00393A rts */
}

int Ea_003834(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x003838u);                    /* 0x003834 bsr.w $38d4 */
    h_38D4(m, r);
    push_long(m, r, 0x00383Cu);                    /* 0x003838 bsr.w $391e */
    h_391E(m, r);
    push_long(m, r, 0x003842u);                    /* 0x00383C jsr $14f1f0.l */
    (void)Ea_14F1F0(m, r);

    /* 0x003842 trap #5: the task yields for a frame; the ABORT capture dumps
     * the pair at this PC, so the translation stops here (SP is back at the
     * entry value, all pushed return addresses popped). */
    return 0;
}
