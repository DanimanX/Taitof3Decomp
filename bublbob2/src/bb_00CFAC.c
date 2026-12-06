/* ROM 0x00CFAC: clear tilemap/gfx RAM banks (0x01B3FE, 0x01B40A, 0x01B416),
 * then if not on round 0x15 (A5+0xF6) and flag A5+0x207 is nonzero, clear
 * script pointers A5+0x150 and A5+0x106; otherwise enter 0x00CFFC (Line-A 0xA01F).
 * Fixed (Codewhale, stack check): the 14-long d0-d7/a0-a4/a6 save frame is written. */
#include "bb_auto.h"

/* ROM 0x01B416: clear 8 KiB of video RAM at 0x616000 (0x800 longs, shared loop
 * at 0x01B420); D0/A0 are saved and restored. */
static int h_01B416(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], sv0 = r->d[0], sva0 = r->a[0];
    uint32_t a0 = 0x00616000u;
    int i;

    wr32(m, sp - 8u, sv0);                     /* 0x01B41C movem.l d0/a0,-(a7) */
    wr32(m, sp - 4u, sva0);
    for (i = 0; i < 0x800; i++, a0 += 4u)      /* 0x01B420 move.w #$7ff,d0 ; dbra */
        wr32(m, a0, 0u);                       /* 0x01B424 move.l #0,(a0)+ */
    r->d[0] = sv0; r->a[0] = sva0;             /* 0x01B42E movem.l (a7)+,d0/a0 */
    r->a[7] = sp + 4u;                         /* 0x01B432 rts */
    return 0;
}

int Bb_00CFAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t svd[8], sva[5], sva6;
    int i;

    svd[0] = r->d[0]; svd[1] = r->d[1]; svd[2] = r->d[2]; svd[3] = r->d[3];
    svd[4] = r->d[4]; svd[5] = r->d[5]; svd[6] = r->d[6]; svd[7] = r->d[7];
    sva[0] = r->a[0]; sva[1] = r->a[1]; sva[2] = r->a[2]; sva[3] = r->a[3];
    sva[4] = r->a[4]; sva6 = r->a[6];
    for (i = 0; i < 8; i++)                    /* 0x00CFAC movem.l d0-d7/a0-a4/a6,-(a7) */
        wr32(m, sp - 0x38u + 4u * (uint32_t)i, svd[i]);
    for (i = 0; i < 5; i++)
        wr32(m, sp - 0x18u + 4u * (uint32_t)i, sva[i]);
    wr32(m, sp - 4u, sva6);
    r->a[7] = sp - 0x38u;
    push_long(m, r, 0x0000CFB6u);              /* 0x00CFB0 jsr 0x01B3FE */
    if (Bb_01B3FE(m, r) < 0) return -1;
    push_long(m, r, 0x0000CFBCu);              /* 0x00CFB6 jsr 0x01B40A */
    if (Bb_01B40A(m, r) < 0) return -1;
    push_long(m, r, 0x0000CFC2u);              /* 0x00CFBC jsr 0x01B416 */
    h_01B416(m, r);
    if (rd16(m, a5 + 0xF6u) == 0x15u || rd8(m, a5 + 0x207u) == 0u) /* 0x00CFC2-0x00CFCE */
        return -1;                             /* 0x00CFFC: executes Line-A 0xA01F at 0x00D060 */
    wr32(m, a5 + 0x150u, 0u);                  /* 0x00CFD2 move.l #$0,$150(a5) */
    wr32(m, a5 + 0x106u, 0u);                  /* 0x00CFDA move.l #$0,$106(a5) */
    r->d[0] = svd[0]; r->d[1] = svd[1]; r->d[2] = svd[2]; r->d[3] = svd[3];
    r->d[4] = svd[4]; r->d[5] = svd[5]; r->d[6] = svd[6]; r->d[7] = svd[7];
    r->a[0] = sva[0]; r->a[1] = sva[1]; r->a[2] = sva[2]; r->a[3] = sva[3];
    r->a[4] = sva[4]; r->a[6] = sva6;          /* 0x00D0B6 movem.l (a7)+,d0-d7/a0-a4/a6 */
    r->a[7] = sp + 4u;                         /* 0x00D0BA rts */
    return 0;
}
