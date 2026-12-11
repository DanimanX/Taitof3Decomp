/* ROM 0x090A94: queue fifteen palette-load commands (0x4604..0x6844,
 * RGB555 tables at 0x90C78..0x90EDC) through the palette queue routine. */
#include "gl_auto.h"

int Gl_090A94(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00090C78u;                     /* 0x090A94 lea $90c78(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x6204u;   /* 0x090A9A move.w #$6204,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;   /* 0x090A9E move.w #$e,d1 */
    push_long(m, r, 0x00090AA8u);              /* 0x090AA2 jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[0] = 0x00090C96u;                     /* 0x090AA8 lea $90c96(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x6244u;   /* 0x090AAE move.w #$6244,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;   /* 0x090AB2 move.w #$e,d1 */
    push_long(m, r, 0x00090ABCu);              /* 0x090AB6 jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[0] = 0x00090CB4u;                     /* 0x090ABC lea $90cb4(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4684u;   /* 0x090AC2 move.w #$4684,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;   /* 0x090AC6 move.w #$e,d1 */
    push_long(m, r, 0x00090AD0u);              /* 0x090ACA jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[0] = 0x00090CD2u;                     /* 0x090AD0 lea $90cd2(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x46C4u;   /* 0x090AD6 move.w #$46c4,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;   /* 0x090ADA move.w #$e,d1 */
    push_long(m, r, 0x00090AE4u);              /* 0x090ADE jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[0] = 0x00090CF0u;                     /* 0x090AE4 lea $90cf0(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4704u;   /* 0x090AEA move.w #$4704,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;   /* 0x090AEE move.w #$e,d1 */
    push_long(m, r, 0x00090AF8u);              /* 0x090AF2 jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[0] = 0x00090D0Eu;                     /* 0x090AF8 lea $90d0e(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4744u;   /* 0x090AFE move.w #$4744,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;   /* 0x090B02 move.w #$e,d1 */
    push_long(m, r, 0x00090B0Cu);              /* 0x090B06 jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[0] = 0x00090D2Cu;                     /* 0x090B0C lea $90d2c(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4784u;   /* 0x090B12 move.w #$4784,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;   /* 0x090B16 move.w #$e,d1 */
    push_long(m, r, 0x00090B20u);              /* 0x090B1A jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[0] = 0x00090D4Au;                     /* 0x090B20 lea $90d4a(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x47C4u;   /* 0x090B26 move.w #$47c4,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;   /* 0x090B2A move.w #$e,d1 */
    push_long(m, r, 0x00090B34u);              /* 0x090B2E jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[0] = 0x00090D68u;                     /* 0x090B34 lea $90d68(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x6804u;   /* 0x090B3A move.w #$6804,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;   /* 0x090B3E move.w #$e,d1 */
    push_long(m, r, 0x00090B48u);              /* 0x090B42 jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[0] = 0x00090D86u;                     /* 0x090B48 lea $90d86(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x6844u;   /* 0x090B4E move.w #$6844,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;   /* 0x090B52 move.w #$e,d1 */
    push_long(m, r, 0x00090B5Cu);              /* 0x090B56 jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[0] = 0x00090E58u;                     /* 0x090B5C lea $90e58(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4604u;   /* 0x090B62 move.w #$4604,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;   /* 0x090B66 move.w #$e,d1 */
    push_long(m, r, 0x00090B70u);              /* 0x090B6A jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[0] = 0x00090E76u;                     /* 0x090B70 lea $90e76(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4D84u;   /* 0x090B76 move.w #$4d84,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;   /* 0x090B7A move.w #$e,d1 */
    push_long(m, r, 0x00090B84u);              /* 0x090B7E jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[0] = 0x00090E94u;                     /* 0x090B84 lea $90e94(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4E04u;   /* 0x090B8A move.w #$4e04,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;   /* 0x090B8E move.w #$e,d1 */
    push_long(m, r, 0x00090B98u);              /* 0x090B92 jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[0] = 0x00090EBEu;                     /* 0x090B98 lea $90ebe(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x6304u;   /* 0x090B9E move.w #$6304,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;   /* 0x090BA2 move.w #$e,d1 */
    push_long(m, r, 0x00090BACu);              /* 0x090BA6 jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[0] = 0x00090EDCu;                     /* 0x090BAC lea $90edc(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x6344u;   /* 0x090BB2 move.w #$6344,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;   /* 0x090BB6 move.w #$e,d1 */
    push_long(m, r, 0x00090BC0u);              /* 0x090BBA jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[7] += 4u;                             /* 0x090BC0 rts */
    return 0;
}
