/* ROM 0x041278: task started at 0x04054A: queue the palettes 0x03EF2C and 0x03F12C, then run 0x0412AE */
#include "kk_auto.h"

/* ROM 0x040E46: queue a palette upload via Kk_0027FA (the ROM yields and retries while all 16 DMA slots are used). */
static int queue_040E46(const f3mem_t *m, f3regs_t *r)
{
    int free_slot = 0;
    for (uint32_t i = 0; i < 16u; i++)
        free_slot |= rd32(m, r->a[5] - 0x028Cu + i * 0x12u) == 0u;
    push_long(m, r, 0x00040E4Au);
    if (Kk_0027FA(m, r) < 0 || !free_slot)
        return -1; /* 0x040E4C (no capture reaches it yet, not counted) */
    r->a[7] += 4u;
    return 0;
}

int Kk_041278(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00041278u: goto L_041278;
    case 0x0004128Eu: goto L_04128E;
    case 0x000412A6u: goto L_0412A6;
    default: return -1;
    }
L_041278:
    r->d[0] = 0x1F00001Fu;                                              /* 0x041278 move.l #$1f00001f,d0 */
    r->a[0] = 0x0003EF2Cu;                                              /* 0x04127E lea $3ef2c(pc),a0 */
    push_long(m, r, 0x00041286u); if (queue_040E46(m, r) < 0) return -1; /* 0x041282 jsr $40e46(pc) */
    push_word(m, r, 0x0001u);                                           /* 0x041286 move.w #$1,-(a7) */
    push_long(m, r, 0x0004128Eu); r->pc = 0x00000A86u; return 0;        /* 0x04128A jsr $a86.w */
L_04128E:
    r->a[7] += 2u;                                                      /* 0x04128E addq.l #2,a7 */
    r->d[0] = 0x12E0001Fu;                                              /* 0x041290 move.l #$12e0001f,d0 */
    r->a[0] = 0x0003F12Cu;                                              /* 0x041296 lea $3f12c(pc),a0 */
    push_long(m, r, 0x0004129Eu); if (queue_040E46(m, r) < 0) return -1; /* 0x04129A jsr $40e46(pc) */
    push_word(m, r, 0x0001u);                                           /* 0x04129E move.w #$1,-(a7) */
    push_long(m, r, 0x000412A6u); r->pc = 0x00000A86u; return 0;        /* 0x0412A2 jsr $a86.w */
L_0412A6:
    r->a[7] += 2u;                                                      /* 0x0412A6 addq.l #2,a7 */
    r->d[6] = 0x000C0000u;                                              /* 0x0412A8 move.l #$c0000,d6 */
    r->pc = 0x000412AEu;
    return Kk_0412AE(m, r);                                             /* falls into 0x0412AE */
}
