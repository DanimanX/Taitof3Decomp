/* ROM 0x03CEAA: accumulate object byte stream into A2+0x8A and counter A2+0x86 until exceeding A2+0x94, latching checksum in A2+0x88. */
#include "kk_auto.h"

int Kk_03CEAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t bz;

    bz = (rd8(m, r->a[2] + 0x2u) & 0x10u);                              /* flag before the write */
    wr8(m, r->a[2] + 0x2u, (uint8_t)(rd8(m, r->a[2] + 0x2u) & ~0x10u)); /* 0x03CEAA bclr #4,$2(a2) */
    if (bz == 0u) goto L_03CEC0;                                        /* 0x03CEB0 beq $3cec0 */
    wr16(m, r->a[2] + 0x86u, 0xFFA6u);                                  /* 0x03CEB2 move.w #$ffa6,$86(a2) */
    wr16(m, r->a[2] + 0x88u, 0u);                                       /* 0x03CEB8 clr.w $88(a2) */
    wr32(m, r->a[2] + 0x8Au, 0u);                                       /* 0x03CEBC clr.l $8a(a2) */
L_03CEC0:
    r->d[0] = rd32(m, r->a[2] + 0x8Au);                                 /* 0x03CEC0 move.l $8a(a2),d0 */
    r->d[1] = r->d[0];                                                  /* 0x03CEC4 move.l d0,d1 */
    r->d[1] = r->d[1] << 8;                                             /* 0x03CEC6 lsl.l #8,d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[0] + 0x17u);        /* 0x03CEC8 move.b $17(a0),d1 */
    wr32(m, r->a[2] + 0x8Au, r->d[1]);                                  /* 0x03CECC move.l d1,$8a(a2) */
    if ((int16_t)rd16(m, r->a[2] + 0x86u) < 0) goto L_03CEE0;           /* 0x03CED0 tst.w $86(a2); 0x03CED4 bmi $3cee0 */
    r->d[1] = 0u;                                                       /* 0x03CED6 moveq #$0,d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[4] + 0x16u);        /* 0x03CED8 move.b $16(a4),d1 */
    wr16(m, r->a[2] + 0x86u, (uint16_t)(rd16(m, r->a[2] + 0x86u) + (uint16_t)r->d[1])); /* 0x03CEDC add.w d1,$86(a2) */
L_03CEE0:
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 0x86u));              /* 0x03CEE0 move.w $86(a2),d1 */
    if ((int16_t)r->d[1] <= (int16_t)rd16(m, r->a[2] + 0x94u)) goto L_03CF16; /* 0x03CEE4 cmp.w $94(a2),d1; 0x03CEE8 ble $3cf16 */
    wr8(m, r->a[2] + 0x2u, (uint8_t)(rd8(m, r->a[2] + 0x2u) | 0x10u));  /* 0x03CEEA bset #4,$2(a2) */
    r->d[1] = rd32(m, r->a[2] + 0x8Au);                                 /* 0x03CEF0 move.l $8a(a2),d1 */
    r->d[0] = r->d[0] & 0x00FF00FFu;                                    /* 0x03CEF4 andi.l #$ff00ff,d0 */
    r->d[1] = r->d[1] & 0x00FF00FFu;                                    /* 0x03CEFA andi.l #$ff00ff,d1 */
    r->d[1] = r->d[1] + r->d[0];                                        /* 0x03CF00 add.l d0,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                     /* 0x03CF02 move.w d1,d0 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x03CF04 swap d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x03CF06 add.w d1,d0 */
    wr16(m, r->a[2] + 0x88u, (uint16_t)r->d[0]);                        /* 0x03CF08 move.w d0,$88(a2) */
    wr16(m, r->a[2] + 0x86u, 0u);                                       /* 0x03CF0C clr.w $86(a2) */
    r->d[0] = 0xFFFFFFFFu;                                              /* 0x03CF10 moveq #$ff,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x03CF12 addq.w #1,d0 */
    r->a[7] += 4u; return 0;                                            /* 0x03CF14 rts */
L_03CF16:
    r->d[0] = 0u;                                                       /* 0x03CF16 moveq #$0,d0 */
    r->a[7] += 4u; return 0;                                            /* 0x03CF18 rts */
}
