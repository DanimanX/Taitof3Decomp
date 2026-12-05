/* ROM 0x09DBDE: clear the two text rows used by the message window and place
 * the 0x09DDB2 tile list into tile group 1.
 *
 *   09DBDE  jsr $1c93c.l        (0x01C93C: fill text row 0x201 with 0xFFFF,
 *                                clear the colour bits of row 0x202)
 *   09DBE4  jsr $9b918.l        (reset the tile-slot map)
 *   09DBEA  pea.l $9ddb2(pc) ; pea.l $0.w ; move.w #$1,-(a7) ; jsr $9b942.l
 *
 * PREFIX ONLY: the 0x09B942 call (0x09DBF6) ends at the Line-A 0xA010 yield
 * inside 0x09B97E (ROM 0x09B9F0), which is where the capture's post state is
 * taken; 0x09DBFC onwards (the four 0x20-byte message-window records built at
 * A5-0x6BB8) has no capture yet.
 *
 * The text-row clear in 0x01C93C goes through Line-A 0xA038 (0x0EE180, the
 * text-cell address) twice, once for row 0x201 and once for row 0x202. */
#include "bb_auto.h"

/* ROM 0x0EA2BC: the 68020 Line-A frame (SR, PC, format 0x28), link.w a6,#0 and
 * movem.l d0/a0 follow; the opcode word at the stacked PC selects the handler
 * ((opcode & 0x7F) * 4 into 0x0EA2E4) and D0 = opcode & 0x7F. The dispatcher
 * reloads D0/A0 from the frame and rtes to opcode+4, so the pushed arguments
 * stay on the caller's stack. */
static int line_a(const f3mem_t *m, f3regs_t *r, uint32_t opc_pc, uint16_t opc,
                  int (*handler)(const f3mem_t *, f3regs_t *))
{
    const uint32_t sv_a6 = r->a[6];
    uint32_t frame;
    int rc;

    r->a[7] -= 8u;                              /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
    wr32(m, r->a[7] + 2u, opc_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(opc & 0x007Fu); /* 0x0EA2D0 */
    push_long(m, r, 0x000EA2DAu);               /* 0x0EA2D4 jsr ([$ea2e4,pc,d0.w*4]) */
    rc = handler(m, r);
    if (rc < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);              /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = frame + 12u;
    return 0;
}

/* ROM 0x01C93C: blank text row 0x201 (224 words of 0xFFFF) and clear the
 * colour bits of row 0x202 (224 words AND 0xFE00), then clear A5+0x344. */
static int sub_01C93C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint16_t d1;

    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x8000u));  /* 0x01C93C move.w -$8000(a5),d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x0064D4u + (uint32_t)(uint16_t)r->d[0] * 2u)); /* 0x01C940 */
    push_word(m, r, 0x0201u);                   /* 0x01C948 move.w #$201,-(a7) */
    push_word(m, r, (uint16_t)r->d[0]);         /* 0x01C94C move.w d0,-(a7) */
    if (line_a(m, r, 0x01C94Eu, 0xA038u, Bb_0EE180) < 0) /* 0x01C94E */
        return -1;
    r->a[7] += 4u;                              /* 0x01C950 nop ; 0x01C952 adda.w #$4,a7 */
    a0 = r->d[0];                               /* 0x01C956 movea.l d0,a0 */

    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x8000u));  /* 0x01C958 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x0064D4u + (uint32_t)(uint16_t)r->d[0] * 2u)); /* 0x01C95C */
    push_word(m, r, 0x0202u);                   /* 0x01C964 move.w #$202,-(a7) */
    push_word(m, r, (uint16_t)r->d[0]);         /* 0x01C968 move.w d0,-(a7) */
    if (line_a(m, r, 0x01C96Au, 0xA038u, Bb_0EE180) < 0) /* 0x01C96A */
        return -1;
    r->a[7] += 4u;                              /* 0x01C96C nop ; 0x01C96E adda.w #$4,a7 */
    a1 = r->d[0];                               /* 0x01C972 movea.l d0,a1 */

    d1 = 0x00DFu;                               /* 0x01C974 move.w #$df,d1 */
    do {
        wr16(m, a0, 0xFFFFu);                   /* 0x01C978 move.w #$ffff,(a0)+ */
        a0 += 2u;
        wr16(m, a1, (uint16_t)(rd16(m, a1) & 0xFE00u)); /* 0x01C97C andi.w #$fe00,(a1)+ */
        a1 += 2u;
        d1 = (uint16_t)(d1 - 1u);               /* 0x01C980 dbra d1 */
    } while (d1 != 0xFFFFu);
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;

    wr8(m, a5 + 0x0344u, 0u);                   /* 0x01C984 clr.b $344(a5) */
    r->a[7] += 4u;                              /* 0x01C988 rts */
    return 0;
}

int Bb_09DBDE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0009DBE4u);               /* 0x09DBDE jsr $1c93c.l */
    if (sub_01C93C(m, r) < 0)
        return -1;

    push_long(m, r, 0x0009DBEAu);               /* 0x09DBE4 jsr $9b918.l */
    if (Bb_09B918(m, r) < 0)
        return -1;

    push_long(m, r, 0x0009DDB2u);               /* 0x09DBEA pea.l $9ddb2(pc) */
    push_long(m, r, 0x00000000u);               /* 0x09DBEE pea.l $0.w */
    push_word(m, r, 0x0001u);                   /* 0x09DBF2 move.w #$1,-(a7) */
    push_long(m, r, 0x0009DBFCu);               /* 0x09DBF6 jsr $9b942.l */
    if (Bb_09B942(m, r) < 0)
        return -1;

    /* 0x09DBFC adda.w #$a,a7: on the captured path the 0x09B942 call is
     * suspended at its 0xA010 yield (0x09B9F0) and the post state is taken
     * there. 0x09DBFC.. (no capture reaches it yet, not counted). */
    return 0;
}
