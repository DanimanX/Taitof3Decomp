     /* ROM 0x0A46B6: increment counter at A1-0x16 and conditionally call Gl_002C50 three times based on flag at A1-0x15 */
     #include "gl_auto.h"

     int Gl_0A46B6(const f3mem_t *m, f3regs_t *r)
     {
         uint32_t sp = r->a[7];
         uint32_t d0 = r->d[0], d1 = r->d[1];
         uint32_t a0 = r->a[0];
         uint16_t v;

         r->a[7] = sp - 12u;                        /* 0x0A46B6 movem.l d0-d1/a0, -(a7) */
         wr32(m, r->a[7] + 0u, d0);
         wr32(m, r->a[7] + 4u, d1);
         wr32(m, r->a[7] + 8u, a0);

         v = rd16(m, r->a[1] - 0x16u);              /* 0x0A46BA addq.w #$1, -$16(a1) */
         wr16(m, r->a[1] - 0x16u, v + 1);

         if ((rd8(m, r->a[1] - 0x15u) & 1u) == 0u) { /* 0x0A46BE btst.b #$0, -$15(a1) ; 0x0A46C4 beq.w */
             /* Branch taken: 0x0A4708 */
             r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0444u; /* 0x0A4708 */
             r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu; /* 0x0A470C */
             r->a[0] = 0x0A4D08u;                   /* 0x0A4710 */
             push_long(m, r, 0x0A471Cu);             /* 0x0A4716 */
             Gl_002C50(m, r);

             r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0484u; /* 0x0A471C */
             r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu; /* 0x0A4720 */
             r->a[0] = 0x0A4D26u;                   /* 0x0A4724 */
             push_long(m, r, 0x0A4730u);             /* 0x0A472A */
             Gl_002C50(m, r);

             r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x04C4u; /* 0x0A4730 */
             r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu; /* 0x0A4734 */
             r->a[0] = 0x0A4DBCu;                   /* 0x0A4738 */
             push_long(m, r, 0x0A4744u);             /* 0x0A473E */
             Gl_002C50(m, r);
         } else {
             /* Branch not taken: 0x0A46C8 */
             r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0444u; /* 0x0A46C8 */
             r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu; /* 0x0A46CC */
             r->a[0] = 0x0A4D80u;                   /* 0x0A46D0 */
             push_long(m, r, 0x0A46DCu);             /* 0x0A46D6 */
             Gl_002C50(m, r);

             r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0484u; /* 0x0A46DC */
             r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu; /* 0x0A46E0 */
             r->a[0] = 0x0A4D9Eu;                   /* 0x0A46E4 */
             push_long(m, r, 0x0A46F0u);             /* 0x0A46EA */
             Gl_002C50(m, r);

             r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x04C4u; /* 0x0A46F0 */
             r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu; /* 0x0A46F4 */
             r->a[0] = 0x0A4D62u;                   /* 0x0A46F8 */
             push_long(m, r, 0x0A4704u);             /* 0x0A46FE */
             Gl_002C50(m, r);
         }

         r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x0A4744 movem.l (a7)+, d0-d1/a0 */
         r->d[1] = rd32(m, r->a[7] + 4u);
         r->a[0] = rd32(m, r->a[7] + 8u);
         r->a[7] = sp + 4u;                         /* 0x0A4748 rts */
         return 0;
     }
     