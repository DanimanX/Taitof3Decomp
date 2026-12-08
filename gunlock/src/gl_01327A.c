     /* ROM 0x01327A: compute and store derived values from two base pointers at A5-0x3D20 and A5-0x3D1C */
     #include "gl_auto.h"

     int Gl_01327A(const f3mem_t *m, f3regs_t *r)
     {
         uint32_t a5 = r->a[5];
         uint32_t sp = r->a[7];
         uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];

         d1 = rd32(m, a5 - 0x3D20u);                /* 0x01327A */
         d2 = rd32(m, a5 - 0x3D1Cu);                /* 0x01327E */

         d0 = d1;                                   /* 0x013282 */
         d0 -= d2;                                  /* 0x013284 */
         d0 += 0x1000u;                             /* 0x013286 */
         wr32(m, a5 - 0x3D10u, d0);                 /* 0x01328C */

         d0 = d1;                                   /* 0x013290 */
         d0 += d2;                                  /* 0x013292 */
         d0 -= 0x1000u;                             /* 0x013294 */
         wr32(m, a5 - 0x3D0Cu, d0);                 /* 0x01329A */

         d2 >>= 8;                                  /* 0x01329E lsr.l #$8 */
         d2 -= 0x10u;                               /* 0x0132A0 */
         wr32(m, a5 - 0x3D18u, d2);                 /* 0x0132A6 */

         d2 -= 0x60u;                               /* 0x0132AA */
         wr32(m, a5 - 0x3D14u, d2);                 /* 0x0132B0 */

         r->d[0] = d0;
         r->d[1] = d1;
         r->d[2] = d2;
         r->a[7] = sp + 4u;                         /* 0x0132B4 rts */
         return 0;
     }
     