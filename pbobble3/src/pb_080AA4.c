/* ROM 0x080AA4: dispatch input-sequence step handler from table at 0x080ABC indexed by A5-0x448. */
#include "pb_auto.h"

int Pb_080AA4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t idx = (int16_t)rd16(m, a5 - 0x0448u);   /* 0x080AA4 move.w -$448(a5), d0 */
    uint32_t fn = rd32(m, 0x00080ABCu + (uint32_t)((int32_t)idx * 4)); /* 0x080AA8 move.l $80abc(pc, d0.w*4), d0 */
    int rc;

    r->d[0] = fn;
    if (fn == 0u) {                                 /* 0x080AB0 beq.b $80ab6 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                              /* 0x080AB6 rts */
        return 0;
    }

    r->a[0] = fn;                                   /* 0x080AB2 movea.l d0, a0 */
    push_long(m, r, 0x00080AB6u);                   /* 0x080AB4 jsr (a0) */
    switch (fn) {
    case 0x00080B30u: rc = Pb_080B30(m, r); break;  /* (no capture reaches it yet, not counted) */
    case 0x00080B62u: rc = Pb_080B62(m, r); break;  /* (no capture reaches it yet, not counted) */
    case 0x00080B94u: rc = Pb_080B94(m, r); break;
    case 0x00080C06u: rc = Pb_080C06(m, r); break;
    case 0x00080C7Au: rc = Pb_080C7A(m, r); break;  /* (no capture reaches it yet, not counted) */
    case 0x00080CE8u: rc = Pb_080CE8(m, r); break;  /* (no capture reaches it yet, not counted) */
    case 0x00080D16u: rc = Pb_080D16(m, r); break;  /* (no capture reaches it yet, not counted) */
    case 0x00080D34u: rc = Pb_080D34(m, r); break;  /* (no capture reaches it yet, not counted) */
    case 0x00080D56u: rc = Pb_080D56(m, r); break;  /* (no capture reaches it yet, not counted) */
    case 0x00080D78u: rc = Pb_080D78(m, r); break;  /* (no capture reaches it yet, not counted) */
    case 0x00080D9Au: rc = Pb_080D9A(m, r); break;  /* (no capture reaches it yet, not counted) */
    default: return -1;
    }
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x080AB6 rts */
    return 0;
}
