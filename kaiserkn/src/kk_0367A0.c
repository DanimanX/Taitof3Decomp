/* ROM 0x0367A0: CPU-fighter AI task entry (second AI set): pop the fighter object into A2, init it (0x02A522),
 * install the AI handler vectors 0x036D42/0x036CFC/0x036B7C/0x036B7C at A2+0x100..0x10C, clear A2+0x11E, then
 * wait frames (0x02A596 -> 0x02A8A2 -> jsr $A86) until A5+0x13A2 is set; afterwards saves SP at A2+0x120
 * and falls into the AI loop 0x0367D6. The verified segment ends at the first frame yield. */
#include "kk_auto.h"

static int entry_0367A0(const f3mem_t *m, f3regs_t *r)
{
    r->a[2] = rd32(m, r->a[7]);                                    /* 0x0367A0 movea.l (a7)+,a2 */
    r->a[7] += 4u;

    push_long(m, r, 0x000367A8u);                                  /* 0x0367A2 jsr $2a522.l */
    if (Kk_02A522(m, r) < 0) {
        return -1;
    }

    wr32(m, r->a[2] + 0x100u, 0x00036D42u);                        /* 0x0367A8 move.l #$36d42,$100(a2) */
    wr32(m, r->a[2] + 0x104u, 0x00036CFCu);                        /* 0x0367B0 move.l #$36cfc,$104(a2) */
    wr32(m, r->a[2] + 0x108u, 0x00036B7Cu);                        /* 0x0367B8 move.l #$36b7c,$108(a2) */
    wr32(m, r->a[2] + 0x10Cu, 0x00036B7Cu);                        /* 0x0367C0 move.l #$36b7c,$10c(a2) */
    wr16(m, r->a[2] + 0x11Eu, 0u);                                 /* 0x0367C8 clr.w $11e(a2) */

    /* ROM 0x02A596: wait-for-round-start loop: jsr 0x02A8A2 (yields one frame), until A5+0x13A2 != 0 */
    push_long(m, r, 0x000367D2u);                                  /* 0x0367CC jsr $2a596.l */
    push_long(m, r, 0x0002A59Au);                                  /* 0x02A596 jsr $2a8a2(pc) */
    push_word(m, r, 0x0001u);                                      /* 0x02A8A2 move.w #$1,-(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w (frame yield) */
    r->pc = 0x00000A86u;
    return 0;
}

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0367A0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0367D2u: goto L_0367D2;   /* other entry of this span */
    default: return entry_0367A0(m, r);
    }

L_0367D2:
    wr32(m, r->a[2] + 0x120u, r->a[7]);                                /* 0x0367D2 move.l a7, $120(a2) */
    return leave(r, 0x0367D6u);
}
