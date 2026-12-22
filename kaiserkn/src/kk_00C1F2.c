/* ROM 0x00C1F2: load the default settings of the ROM region into A5+0x314C and save them. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_00C1F2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00C206u: goto L_00C206;          /* region tables (0x1FFFFE is a ROM constant: only one runs per region) */
    case 0x00C224u: goto L_00C224;          /* region tables (0x1FFFFE is a ROM constant: only one runs per region) */
    default: break;
    }
    if (rd16(m, 0x1FFFFEu) == 2u) goto L_00C224;                     /* 0x00C1F2 cmpi.w #$2, $1ffffe.l ; 0x00C1FA beq.b $c224 */
    if (rd16(m, 0x1FFFFEu) == 3u) goto L_00C242;                     /* 0x00C1FC cmpi.w #$3, $1ffffe.l ; 0x00C204 beq.b $c242 */
L_00C206:
    r->a[0] = 0x00BF74u;                                             /* 0x00C206 lea.l $bf74(pc), a0 */
    r->a[1] = r->a[5] + 0x314Cu;                                     /* 0x00C20A lea.l $314c(a5), a1 */
    r->d[0] = 0xFu;                                                  /* 0x00C20E moveq #$f, d0 */
L_00C210:
    wr16(m, r->a[1], rd16(m, r->a[0]));                              /* 0x00C210 move.w (a0)+, (a1)+ */
    r->a[0] += 2u;
    r->a[1] += 2u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x00C212 dbra d0, $c210 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_00C210;
    wr8(m, r->a[5] + 0x3151u, rd8(m, 0x1FFFFFu));                    /* 0x00C216 move.b $1fffff.l, $3151(a5) */
    CALL(Kk_00C116, 0x00C116u, 0x00C222u);                           /* 0x00C21E jsr $c116(pc) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x00C222 rts */
    r->a[7] += 4u;
    return 0;
L_00C224:
    r->a[0] = 0x00BF94u;                                             /* 0x00C224 lea.l $bf94(pc), a0 */
    r->a[1] = r->a[5] + 0x314Cu;                                     /* 0x00C228 lea.l $314c(a5), a1 */
    r->d[0] = 0xFu;                                                  /* 0x00C22C moveq #$f, d0 */
L_00C22E:
    wr16(m, r->a[1], rd16(m, r->a[0]));                              /* 0x00C22E move.w (a0)+, (a1)+ */
    r->a[0] += 2u;
    r->a[1] += 2u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x00C230 dbra d0, $c22e */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_00C22E;
    wr8(m, r->a[5] + 0x3151u, rd8(m, 0x1FFFFFu));                    /* 0x00C234 move.b $1fffff.l, $3151(a5) */
    CALL(Kk_00C116, 0x00C116u, 0x00C240u);                           /* 0x00C23C jsr $c116(pc) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x00C240 rts */
    r->a[7] += 4u;
    return 0;
L_00C242:
    r->a[0] = 0x00BFB4u;                                             /* 0x00C242 lea.l $bfb4(pc), a0 */
    r->a[1] = r->a[5] + 0x314Cu;                                     /* 0x00C246 lea.l $314c(a5), a1 */
    r->d[0] = 0xFu;                                                  /* 0x00C24A moveq #$f, d0 */
L_00C24C:
    wr16(m, r->a[1], rd16(m, r->a[0]));                              /* 0x00C24C move.w (a0)+, (a1)+ */
    r->a[0] += 2u;
    r->a[1] += 2u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x00C24E dbra d0, $c24c */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_00C24C;
    wr8(m, r->a[5] + 0x3151u, rd8(m, 0x1FFFFFu));                    /* 0x00C252 move.b $1fffff.l, $3151(a5) */
    CALL(Kk_00C116, 0x00C116u, 0x00C25Eu);                           /* 0x00C25A jsr $c116(pc) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x00C25E rts */
    r->a[7] += 4u;
    return 0;
}
