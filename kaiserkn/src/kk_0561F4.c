/* ROM 0x0561F4: compute quote/message index from A0+0x56, queue text script via 0x05C6D8, and set A5-0x7EBC to 0x78. */
#include "kk_auto.h"

/* ROM 0x0561B8: compute ending/quote table index from D0 (negative D0 adds 0x58). */
static int helper_0561B8(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    if ((int32_t)r->d[0] >= 0) {                                   /* 0x0561B8..0x0561BA tst.l d0 ; bmi.b $561ee */
        /* 0x0561BC (not counted: impossible, D0 is a constant whose sign does not lead here) */
        return -1;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0058u)); /* 0x0561EE addi.w #$58,d0 */
    r->a[7] += 4u;                                                 /* 0x0561F2 rts */
    return 0;
}

/* ROM 0x05C6D8: dispatch text script setup via 0x056CE4 (when ROM 0x1FFFFE != 1). */
static int helper_05C6D8(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x05C6D8u;
    if (Kk_05C6D8(m, r) < 0) return -1;
    return r->pc == 0x000A86u ? -1 : 0;   /* a yield here has no resume point in this file */
}

int Kk_0561F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    int rc;

    if (r->pc == 0x056222u) goto L_056222;
    r->d[0] = set_word(0x80000000u, rd16(m, r->a[0] + 0x56u));     /* 0x0561F4..0x0561FA move.l #$80000000,d0 ; move.w $56(a0),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[1] + 0x56u));         /* 0x0561FE move.w $56(a1),d1 */
    push_long(m, r, 0x00056208u);                                  /* 0x056202 jsr $561b8.l */
    rc = helper_0561B8(m, r);
    if (rc < 0) {
        return rc;
    }

    r->a[0] = a5 + 0x6335u;                                        /* 0x056208 lea.l $6335(a5),a0 */
    d0w = (uint16_t)r->d[0];
    wr16(m, r->a[0] + 3u, d0w);                                    /* 0x05620C move.w d0,$3(a0) */
    d0w = (uint16_t)((d0w & 0x00FFu) + 0xFF00u);                   /* 0x056210..0x056214 andi.w #$ff,d0 ; addi.w #$ff00,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], 3u);                               /* 0x056218 move.w #$3,d1 */
    push_long(m, r, 0x00056222u);                                  /* 0x05621C jsr $5c6d8.l */
    rc = helper_05C6D8(m, r);
    if (rc < 0) {
        return rc;
    }

L_056222:
    wr16(m, a5 - 0x7EBCu, 0x0078u);                                /* 0x056222 move.w #$78,-$7ebc(a5) */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                                     /* 0x056228 rts */
    return 0;
}
