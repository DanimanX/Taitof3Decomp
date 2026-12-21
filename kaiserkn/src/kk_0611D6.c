/* ROM 0x0611D6, 0x0611E8: cutscene/demo task body (pointer at 0x0608DC), entry segment up to the first
   yield: line-RAM priority fill 0x1356 (0x048196), mode 3 (0x05FD28), line fill 0x40E2 (0x04817C), two
   palette/object loads from 0x06538E (0x065640), A5-0x7ED4 = 0x78, seven sprite-group setups (0x05FB48),
   then the per-frame updates 0x06184C/0x06185C/0x061870 and jsr $A86. The rest of the script (0x0612A2..)
   runs on later frames and is not translated yet. 0x0611E8 is Ghidra's bogus entry in the middle of the
   jsr $5fd28.l at 0x0611E4 (covered here). */
#include "kk_auto.h"

/* ROM 0x048196 (helper): for each of the 4 nibbles of D0.w (high first) that is nonzero, fill 0xE0 words of
   line RAM 0x62B000 + (A5-0x7EF8) with (first word & 0xFFF0) | nibble, block stride 0x200. */
static void sKk_048196(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;
    uint16_t d0 = (uint16_t)r->d[0], d1 = (uint16_t)r->d[1], d3 = 0, d4;

    push_long(m, r, r->d[4]);                                      /* 0x048196 movem.l d2-d4,-(a7) */
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    a0 = 0x0062B000u + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x04819C lea ; 0x0481A2 adda.w -$7ef8(a5),a0 */
    for (d4 = 3u;; ) {                                             /* 0x04819A moveq #$3,d4 */
        d0 = (uint16_t)((d0 << 4) | (d0 >> 12));                   /* 0x0481A6 rol.w #$4,d0 */
        d1 = (uint16_t)(d0 & 0x000Fu);                             /* 0x0481A8 move.w d0,d1 ; 0x0481AA andi.w #$f,d1 */
        if (d1 != 0u) {                                            /* 0x0481AE beq.b $481d0 */
            d1 = (uint16_t)(d1 | (rd16(m, a0) & 0xFFF0u));         /* 0x0481B0..0x0481B6 */
            for (d3 = 0x00DFu;; ) {                                /* 0x0481B8 move.w #$df,d3 */
                wr16(m, a0, d1); a0 += 2u;                         /* 0x0481BC move.w d1,(a0)+ */
                if (d3-- == 0u) break;                             /* 0x0481BE dbra d3,$481bc */
            }
            a0 += 0x40u;                                           /* 0x0481C2 lea.l $40(a0),a0 */
        } else {
            a0 += 0x200u;                                          /* 0x0481D0 lea.l $200(a0),a0 */
        }
        if (d4-- == 0u) break;                                     /* 0x0481C6 / 0x0481D4 dbra d4,$481a6 */
    }
    (void)d3;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->a[0] = a0;
    r->d[2] = rd32(m, r->a[7]);                                    /* 0x0481CA movem.l (a7)+,d2-d4 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                                 /* 0x0481CE rts */
}

static int sprite_group(const f3mem_t *m, f3regs_t *r, uint32_t d0, uint32_t ret)
{
    r->d[0] = d0;                                                  /* moveq / move.l #..,d0 */
    r->d[4] = 0u;                                                  /* moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* move.b #$ff,d1 */
    push_long(m, r, ret);                                          /* jsr $5fb48.l */
    return Kk_05FB48(m, r);
}

int Kk_0611D6(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 0x1356u);                          /* 0x0611D6 move.w #$1356,d0 */
    push_long(m, r, 0x000611E0u);                                  /* 0x0611DA jsr $48196.l */
    sKk_048196(m, r);
    r->d[0] = set_word(r->d[0], 0x0003u);                          /* 0x0611E0 move.w #$3,d0 */
    push_long(m, r, 0x000611EAu);                                  /* 0x0611E4 jsr $5fd28.l */
    if (Kk_05FD28(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], 0x40E2u);                          /* 0x0611EA move.w #$40e2,d0 */
    push_long(m, r, 0x000611F4u);                                  /* 0x0611EE jsr $4817c.l */
    if (Kk_04817C(m, r) < 0)
        return -1;
    r->a[0] = 0x0006538Eu;                                         /* 0x0611F4 lea.l $6538e.l,a0 */
    r->d[0] = set_word(r->d[0], 0x0000u);                          /* 0x0611FA move.w #$0,d0 */
    push_long(m, r, 0x00061204u);                                  /* 0x0611FE jsr $65640.l */
    if (Kk_065640(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], 0x0001u);                          /* 0x061204 move.w #$1,d0 */
    push_long(m, r, 0x0006120Eu);                                  /* 0x061208 jsr $65640.l */
    if (Kk_065640(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7ED4u, 0x0078u);                           /* 0x06120E move.w #$78,-$7ed4(a5) */
    if (sprite_group(m, r, 0x0000003Du, 0x00061222u) < 0) return -1; /* 0x061214..0x06121C */
    if (sprite_group(m, r, 0x0001003Fu, 0x00061234u) < 0) return -1; /* 0x061222..0x06122E */
    if (sprite_group(m, r, 0x00020040u, 0x00061246u) < 0) return -1; /* 0x061234..0x061240 */
    if (sprite_group(m, r, 0x00030052u, 0x00061258u) < 0) return -1; /* 0x061246..0x061252 */
    if (sprite_group(m, r, 0x00040053u, 0x0006126Au) < 0) return -1; /* 0x061258..0x061264 */
    if (sprite_group(m, r, 0x00050054u, 0x0006127Cu) < 0) return -1; /* 0x06126A..0x061276 */
    if (sprite_group(m, r, 0x00060055u, 0x0006128Eu) < 0) return -1; /* 0x06127C..0x061288 */

    push_long(m, r, 0x00061292u);                                  /* 0x06128E jsr $6184c(pc) */
    if (Kk_06184C(m, r) < 0)
        return -1;
    push_long(m, r, 0x00061296u);                                  /* 0x061292 jsr $6185c(pc) */
    if (Kk_06185C(m, r) < 0)
        return -1;
    push_long(m, r, 0x0006129Au);                                  /* 0x061296 jsr $61870(pc) */
    if (Kk_061870(m, r) < 0)
        return -1;
    push_word(m, r, 0x0001u);                                      /* 0x06129A move.w #$1,-(a7) */
    push_long(m, r, 0x000612A2u);                                  /* 0x06129E jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
