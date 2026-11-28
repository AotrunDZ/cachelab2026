/*
请注意，你的代码不能出现任何 int/short/char/float/double/auto 等局部变量/函数传参，
我们仅允许使用 reg 定义的寄存器变量。
其中 reg 等价于一个 int。

你不能自己申请额外的内存，即不能使用 new/malloc，
作为补偿我们传入了一段 buffer，大小为 BUFFER_SIZE = 64，你可以视情况使用。

我们的数组按照 A, B, C, buffer 的顺序在内存上连续紧密排列，
且 &A = 0x30000000（这是模拟的设定，不是 A 的真实地址）

如果你需要以更自由的方式访问内存，你可以以相对 A 的方式访问，
比如 A[100]，用 *(0x30000000) 是无法访问到的。

如果你有定义常量的需求（更严谨的说法是，你想定义的是汇编层面的立即数，
不应该占用寄存器），请参考下面这种方式使用宏定义来完成。
*/

#include "cachelab.h"

#define m case0_m
#define n case0_n
#define p case0_p

// 我们用这个 2*2*2 的矩阵乘法来演示寄存器是怎么被分配的
void gemm_case0(ptr_reg A, ptr_reg B, ptr_reg C, ptr_reg buffer)
{ // allocate 0 1 2 3
  for (reg i = 0; i < m; ++i)
  { // allocate 4
    for (reg j = 0; j < p; ++j)
    {               // allocate 5
      reg tmpc = 0; // allocate 6
      for (reg k = 0; k < n; ++k)
      {                          // allocate 7
        reg tmpa = A[i * n + k]; // allocate 8
        reg tmpb = B[k * p + j]; // allocate 9
        tmpc += tmpa * tmpb;
      } // free 9 8
      // free 7
      C[i * p + j] = tmpc;
    } // free 6
    // free 5
  }
  // free 4
} // free 3 2 1 0

#undef m
#undef n
#undef p

void gemm_4x4(ptr_reg& A, ptr_reg& B, ptr_reg& C, reg m_val, reg n_val, reg p_val)
{
  for (reg i = 0; i < m_val; i += 4)
  {
    reg j = 0;
    reg j_step = 4;
    if ((i & 4) != 0)
    {
      j = p_val - 4;
      j_step = -4;
    }
    for (reg j_cnt = 0; j_cnt < p_val; j_cnt += 4, j += j_step)
    {
      reg c00 = 0, c01 = 0, c02 = 0, c03 = 0;
      reg c10 = 0, c11 = 0, c12 = 0, c13 = 0;
      reg c20 = 0, c21 = 0, c22 = 0, c23 = 0;
      reg c30 = 0, c31 = 0, c32 = 0, c33 = 0;
      reg k = 0;
      reg k_step = 1;
      if ((m_val == 16 && ((i ^ j) & 4) != 0) || (m_val != 16 && (j & 4) != 0))
      {
        k = n_val - 1;
        k_step = -1;
      }
      for (reg cnt = 0; cnt < n_val; ++cnt, k += k_step)
      {
        reg b0 = B[k * p_val + j];
        reg b1 = B[k * p_val + j + 1];
        reg b2 = B[k * p_val + j + 2];
        reg b3 = B[k * p_val + j + 3];
        {
          reg a = A[i * n_val + k];
          c00 += a * b0;
          c01 += a * b1;
          c02 += a * b2;
          c03 += a * b3;
        }
        {
          reg a = A[(i + 1) * n_val + k];
          c10 += a * b0;
          c11 += a * b1;
          c12 += a * b2;
          c13 += a * b3;
        }
        {
          reg a = A[(i + 2) * n_val + k];
          c20 += a * b0;
          c21 += a * b1;
          c22 += a * b2;
          c23 += a * b3;
        }
        {
          reg a = A[(i + 3) * n_val + k];
          c30 += a * b0;
          c31 += a * b1;
          c32 += a * b2;
          c33 += a * b3;
        }
      }
      C[i * p_val + j] = c00;
      C[i * p_val + j + 1] = c01;
      C[i * p_val + j + 2] = c02;
      C[i * p_val + j + 3] = c03;
      C[(i + 1) * p_val + j] = c10;
      C[(i + 1) * p_val + j + 1] = c11;
      C[(i + 1) * p_val + j + 2] = c12;
      C[(i + 1) * p_val + j + 3] = c13;
      C[(i + 2) * p_val + j] = c20;
      C[(i + 2) * p_val + j + 1] = c21;
      C[(i + 2) * p_val + j + 2] = c22;
      C[(i + 2) * p_val + j + 3] = c23;
      C[(i + 3) * p_val + j] = c30;
      C[(i + 3) * p_val + j + 1] = c31;
      C[(i + 3) * p_val + j + 2] = c32;
      C[(i + 3) * p_val + j + 3] = c33;
    }
  }
}

void gemm_case1(ptr_reg A, ptr_reg B, ptr_reg C, ptr_reg buffer)
{
  gemm_4x4(A, B, C, case1_m, case1_n, case1_p);
}

void gemm_case2(ptr_reg A, ptr_reg B, ptr_reg C, ptr_reg buffer)
{
  gemm_4x4(A, B, C, case2_m, case2_n, case2_p);
}

#define m case3_m
#define n case3_n
#define p case3_p

void gemm_case3(ptr_reg A, ptr_reg B, ptr_reg C, ptr_reg buffer)
{
  for (reg i = 0; i < m; i += 3)
  {
    for (reg j = 0; j < 24; j += 8)
    {
      reg c00 = 0, c01 = 0, c02 = 0, c03 = 0, c04 = 0, c05 = 0, c06 = 0, c07 = 0;
      reg c10 = 0, c11 = 0, c12 = 0, c13 = 0, c14 = 0, c15 = 0, c16 = 0, c17 = 0;
      reg c20 = 0, c21 = 0, c22 = 0, c23 = 0, c24 = 0, c25 = 0, c26 = 0, c27 = 0;
      if ((j & 8) == 0)
      {
        for (reg k = 0; k < n; ++k)
        {
          reg a0 = A[i * n + k];
          reg a1 = A[(i + 1) * n + k];
          reg a2 = A[(i + 2) * n + k];
          {
            reg b = B[k * p + j];
            c00 += a0 * b;
            c10 += a1 * b;
            c20 += a2 * b;
          }
          {
            reg b = B[k * p + j + 1];
            c01 += a0 * b;
            c11 += a1 * b;
            c21 += a2 * b;
          }
          {
            reg b = B[k * p + j + 2];
            c02 += a0 * b;
            c12 += a1 * b;
            c22 += a2 * b;
          }
          {
            reg b = B[k * p + j + 3];
            c03 += a0 * b;
            c13 += a1 * b;
            c23 += a2 * b;
          }
          {
            reg b = B[k * p + j + 4];
            c04 += a0 * b;
            c14 += a1 * b;
            c24 += a2 * b;
          }
          {
            reg b = B[k * p + j + 5];
            c05 += a0 * b;
            c15 += a1 * b;
            c25 += a2 * b;
          }
          {
            reg b = B[k * p + j + 6];
            c06 += a0 * b;
            c16 += a1 * b;
            c26 += a2 * b;
          }
          {
            reg b = B[k * p + j + 7];
            c07 += a0 * b;
            c17 += a1 * b;
            c27 += a2 * b;
          }
        }
      }
      else
      {
        for (reg k = n - 1; k >= 0; --k)
        {
          reg a0 = A[i * n + k];
          reg a1 = A[(i + 1) * n + k];
          reg a2 = A[(i + 2) * n + k];
          {
            reg b = B[k * p + j];
            c00 += a0 * b;
            c10 += a1 * b;
            c20 += a2 * b;
          }
          {
            reg b = B[k * p + j + 1];
            c01 += a0 * b;
            c11 += a1 * b;
            c21 += a2 * b;
          }
          {
            reg b = B[k * p + j + 2];
            c02 += a0 * b;
            c12 += a1 * b;
            c22 += a2 * b;
          }
          {
            reg b = B[k * p + j + 3];
            c03 += a0 * b;
            c13 += a1 * b;
            c23 += a2 * b;
          }
          {
            reg b = B[k * p + j + 4];
            c04 += a0 * b;
            c14 += a1 * b;
            c24 += a2 * b;
          }
          {
            reg b = B[k * p + j + 5];
            c05 += a0 * b;
            c15 += a1 * b;
            c25 += a2 * b;
          }
          {
            reg b = B[k * p + j + 6];
            c06 += a0 * b;
            c16 += a1 * b;
            c26 += a2 * b;
          }
          {
            reg b = B[k * p + j + 7];
            c07 += a0 * b;
            c17 += a1 * b;
            c27 += a2 * b;
          }
        }
      }
      C[i * p + j] = c00;
      C[i * p + j + 1] = c01;
      C[i * p + j + 2] = c02;
      C[i * p + j + 3] = c03;
      C[i * p + j + 4] = c04;
      C[i * p + j + 5] = c05;
      C[i * p + j + 6] = c06;
      C[i * p + j + 7] = c07;
      C[(i + 1) * p + j] = c10;
      C[(i + 1) * p + j + 1] = c11;
      C[(i + 1) * p + j + 2] = c12;
      C[(i + 1) * p + j + 3] = c13;
      C[(i + 1) * p + j + 4] = c14;
      C[(i + 1) * p + j + 5] = c15;
      C[(i + 1) * p + j + 6] = c16;
      C[(i + 1) * p + j + 7] = c17;
      C[(i + 2) * p + j] = c20;
      C[(i + 2) * p + j + 1] = c21;
      C[(i + 2) * p + j + 2] = c22;
      C[(i + 2) * p + j + 3] = c23;
      C[(i + 2) * p + j + 4] = c24;
      C[(i + 2) * p + j + 5] = c25;
      C[(i + 2) * p + j + 6] = c26;
      C[(i + 2) * p + j + 7] = c27;
    }
    // 剩余最后 3 列 (j = 24, 25, 26)
    reg c00 = 0, c01 = 0, c02 = 0;
    reg c10 = 0, c11 = 0, c12 = 0;
    reg c20 = 0, c21 = 0, c22 = 0;
    for (reg k = n - 1; k >= 0; --k)
    {
      reg a0 = A[i * n + k];
      reg a1 = A[(i + 1) * n + k];
      reg a2 = A[(i + 2) * n + k];
      {
        reg b = B[k * p + 24];
        c00 += a0 * b;
        c10 += a1 * b;
        c20 += a2 * b;
      }
      {
        reg b = B[k * p + 25];
        c01 += a0 * b;
        c11 += a1 * b;
        c21 += a2 * b;
      }
      {
        reg b = B[k * p + 26];
        c02 += a0 * b;
        c12 += a1 * b;
        c22 += a2 * b;
      }
    }
    C[i * p + 24] = c00;
    C[i * p + 25] = c01;
    C[i * p + 26] = c02;
    C[(i + 1) * p + 24] = c10;
    C[(i + 1) * p + 25] = c11;
    C[(i + 1) * p + 26] = c12;
    C[(i + 2) * p + 24] = c20;
    C[(i + 2) * p + 25] = c21;
    C[(i + 2) * p + 26] = c22;
  }
}

#undef m
#undef n
#undef p