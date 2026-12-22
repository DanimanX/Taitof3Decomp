/* ROM 0x056006: caption of the presentation: 2 lines of text at 0x6104C8 and 0x6104A4; a task body */
#include "kk_auto.h"

/* ROM 0x0024D6: clear the character layer 0x610000 and its line scroll */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{

    r->a[0] = 0x00610000u;                                             /* 0x0024D6 lea.l $610000.l, a0 */
    r->d[1] = 0x00001000u;                                             /* 0x0024DC move.l #$1000, d1 */
    push_long(m, r, 0x000024E8u);                                      /* 0x0024E2 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A000u;                                             /* 0x0024E8 lea.l $62a000.l, a0 */
    r->d[1] = 0x00000200u;                                             /* 0x0024EE move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                              /* 0x0024F4 move.w #$3f, d0 */
    { const uint32_t ret = rd32(m, r->a[7]); if (Kk_001FC6(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x0024F8 jmp $1fc6.l */
}

/* ROM 0x04813E: print the text A1 (0x048146 per letter) */
static int sKk_04813E(const f3mem_t *m, f3regs_t *r)
{

    switch (r->pc) {
    default: goto L_04813E;
    }

L_04813C:
    push_long(m, r, 0x0004813Eu);                                      /* 0x04813C bsr.b $48146 */
    if (Kk_048146(m, r) < 0) return -1;
L_04813E:
    r->d[0] = set_word(r->d[0], 0u);                                   /* 0x04813E clr.w d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[1]);               /* 0x048140..0x048142 move.b (a1)+, d0 ; bne.b $4813c */
    r->a[1] += 1u;
    if ((uint8_t)r->d[0] != 0u) goto L_04813C;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x048144 rts  */
    return 0;
}


int Kk_056006(const f3mem_t *m, f3regs_t *r)
{

    switch (r->pc) {
    case 0x00056006u: goto L_056006;
    case 0x00056018u: goto L_056018;
    case 0x0005604Au: goto L_05604A;
    case 0x00056010u: goto L_056010;
    default: goto L_056006;
    }

L_056006:
    push_long(m, r, 0x0005600Cu);                                      /* 0x056006 jsr $24d6.l */
    if (sKk_0024D6(m, r) < 0) return -1;
    push_long(m, r, 0x00056010u);                                      /* 0x05600C jsr $5609a(pc) */
    if (Kk_05609A(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_056010:
    push_word(m, r, 0x0008u);                                          /* 0x056010 move.w #$8, -(a7) */
    push_long(m, r, 0x00056018u);                                      /* 0x056014 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_056018:
    r->a[7] += 2u;                                                     /* 0x056018 addq.l #$2, a7 */
    r->d[0] = 0xC66A0000u;                                             /* 0x05601A move.l #$c66a0000, d0 */
    r->a[0] = 0x006104C8u;                                             /* 0x056020 lea.l $6104c8.l, a0 */
    r->a[1] = 0x0005604Eu;                                             /* 0x056026 lea.l $5604e(pc), a1 */
    push_long(m, r, 0x00056030u);                                      /* 0x05602A jsr $4813e.l */
    if (sKk_04813E(m, r) < 0) return -1;
    r->d[0] = 0xC66A0000u;                                             /* 0x056030 move.l #$c66a0000, d0 */
    r->a[0] = 0x006104A4u;                                             /* 0x056036 lea.l $6104a4.l, a0 */
    r->a[1] = 0x00056053u;                                             /* 0x05603C lea.l $56053(pc), a1 */
    push_long(m, r, 0x00056046u);                                      /* 0x056040 jsr $4813e.l */
    if (sKk_04813E(m, r) < 0) return -1;
    push_long(m, r, 0x0005604Au);                                      /* 0x056046 jsr $560be(pc) */
    r->pc = 0x000560BEu;
    if (Kk_0560BE(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_05604A:
    push_long(m, r, 0x0005604Eu);                                      /* 0x05604A jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
}
