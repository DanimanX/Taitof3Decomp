/* ROM 0x0C38F0: fire a sound cue for the object in A4 — take the word index at
 * A4+0x4E, look it up in the 3-word table at 0x0C38EA (0x0092, 0x0091, 0x004B)
 * with a sign-extended word index scaled by 2, load it into the low word of D3,
 * push it as the sound id and hand it to the sound queue at 0x2F3A:
 *
 *   0C38F0  d3.w = word A4+0x4E                     (index 0..2)
 *   0C38F4  d3.w = word 0C38EA[PC + d3.w*2]         (sound id)
 *   0C38F8  move.w d3,-(a7)
 *   0C38FA  jsr $2F3A.l
 *   0C3900  addq.l #2,a7
 *   0C3902  rts
 *
 * The only state this routine leaves behind is the new low word of D3; the
 * RAM writes come from the 0x2F3A sound queue (DPRAM ring, A5-0x7E18/1A/1C/19
 * shadows, note tables). */
#include "ea_auto.h"

static int ea_0c38f0_body(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = rd16(m, r->a[4] + 0x004Eu);         /* 0x0C38F0 move.w $4e(a4),d3 */
    uint16_t id = rd16(m, 0x000C38EAu
                       + (uint32_t)((int32_t)(int16_t)idx * 2)); /* 0x0C38F4 */

    r->d[3] = set_word(r->d[3], id);                   /* 0x0C38F4 move.w ...,d3 */

    push_word(m, r, id);                               /* 0x0C38F8 move.w d3,-(a7) */
    push_long(m, r, 0x000C3900u);                      /* 0x0C38FA jsr $2f3a.l */
    Ea_002F3A(m, r);                                   /* 0x0C38FA */

    r->a[7] += 2u;                                     /* 0x0C3900 addq.l #2,a7 */
    return 0;                                          /* 0x0C3902 rts */
}

/* 0x0C38F0 leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_0C38F0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_0c38f0_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
