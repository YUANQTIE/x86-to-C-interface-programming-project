# x86-to-C-interface-programming-project

This project implements a dot product kernel, sdot = Σ A[i] × B[i], in both C and x86-64 assembly, using single-precision floating-point vectors. The x86-64 kernel is written using scalar single-precision SIMD instructions on the XMM registers, and is called from a C program through the Windows x64 calling convention. Both kernels are timed at vector sizes of 2^20, 2^24, and 2^28 in Debug and Release mode, and their outputs are compared to check the correctness of the x86-64 implementation. 

**You may check out a video detailing the implementation through this link**
> https://drive.google.com/file/d/15tswlT0NBeE7DOmPljAJtozrenMx4hm4/view?usp=sharing

## DEBUG MODE 

| # of Inputs | 1st 5 Elements | C Kernel | x86-64 Kernel | Correctness Check |
| --- | --- | --- | --- | --- |
| 2<sup>20</sup> | <img width="323" height="167" alt="image" src="https://github.com/user-attachments/assets/d156dc50-c57f-472a-9103-be26437718a8" /> | <img width="217" height="486" alt="image" src="https://github.com/user-attachments/assets/2b10f22b-851d-45e8-8c6e-30e8f9d63fb3" /> | <img width="232" height="490" alt="image" src="https://github.com/user-attachments/assets/f181ce32-d2c3-4301-a7d7-3dc9803a8360" /> | <img width="742" height="100" alt="image" src="https://github.com/user-attachments/assets/cfd94ee4-8179-4390-988f-f4023d9def2c" /> |
| 2<sup>24</sup> | <img width="333" height="172" alt="image" src="https://github.com/user-attachments/assets/ce8bedbb-fe76-4050-9216-bbf97f9ef997" /> | <img width="255" height="492" alt="image" src="https://github.com/user-attachments/assets/1ff6f63d-5f1b-4f45-9bb7-035c4082fb2b" /> | <img width="250" height="490" alt="image" src="https://github.com/user-attachments/assets/35844d84-cae2-4db1-bd6f-fd5be1d9ee71" /> | <img width="758" height="102" alt="image" src="https://github.com/user-attachments/assets/bf83eb15-4ae8-4f81-94ec-b94caab2449e" /> |
| 2<sup>28</sup> |  <img width="330" height="170" alt="image" src="https://github.com/user-attachments/assets/c1d8d438-602c-470a-b6e9-7a4d804ce16e" /> | <img width="251" height="490" alt="image" src="https://github.com/user-attachments/assets/e2e7f3ec-ea04-4b85-88eb-3cbe1b75a1a0" /> | <img width="247" height="492" alt="image" src="https://github.com/user-attachments/assets/83dcaa50-cd43-417b-8e6f-45478e503bf7" /> | <img width="782" height="97" alt="image" src="https://github.com/user-attachments/assets/34bc04e2-2930-4c60-baf7-249c0d3a1d1f" /> |


## RELEASE MODE

| # of Inputs | 1st 5 Elements | C Kernel | x86-64 Kernel | Correctness Check |
| --- | --- | --- | --- | --- |
| 2<sup>20</sup> | <img width="332" height="170" alt="image" src="https://github.com/user-attachments/assets/0472b535-4124-4410-9c33-2cd11158c2ec" /> | <img width="217" height="492" alt="image" src="https://github.com/user-attachments/assets/e7e6b238-c83e-4e64-88b0-a22023ab9f7b" /> | <img width="242" height="492" alt="image" src="https://github.com/user-attachments/assets/d5f40477-74ba-445f-b4a8-e22cf5782b6f" /> | <img width="730" height="100" alt="image" src="https://github.com/user-attachments/assets/d6338f76-d56c-4486-a687-2599b9d8781f" /> |
| 2<sup>24</sup> | <img width="327" height="173" alt="image" src="https://github.com/user-attachments/assets/6b5b83e8-1dd7-4fd3-a2f4-c8bcb8f643c1" /> | <img width="240" height="491" alt="image" src="https://github.com/user-attachments/assets/40bc3670-adea-4307-a946-c13aede3c01a" /> | <img width="240" height="488" alt="image" src="https://github.com/user-attachments/assets/2cbf59da-8b7c-4a51-bcd8-f625c4ae8ea1" /> | <img width="767" height="102" alt="image" src="https://github.com/user-attachments/assets/5a018218-3735-411f-a030-b6d42bab03e7" /> |
| 2<sup>28</sup> | <img width="320" height="168" alt="image" src="https://github.com/user-attachments/assets/f7961f20-a47e-4e0a-9ecc-181d750ebe28" /> | <img width="247" height="493" alt="image" src="https://github.com/user-attachments/assets/5e8874ac-2648-4ce2-a82e-fbf4088095b0" /> | <img width="246" height="488" alt="image" src="https://github.com/user-attachments/assets/b4ab742d-eb67-4cf2-965e-a337703c14dc" /> | <img width="782" height="98" alt="image" src="https://github.com/user-attachments/assets/dedf6d3a-a0c7-4f1e-a4a0-89dc089298a7" /> |


## Comparative Execution Time

Average execution time over 20 runs (ms):

| Mode | n | C Kernel (ms) | x86-64 Kernel (ms) | % Difference |
|---|---|---|---|---|
| Debug | 2^20 | 4.30 | 1.15 | 115.60% |
| Debug | 2^24 | 60.05 | 15.40 | 118.36% |
| Debug | 2^28 | 968.50 | 242.20 | 119.98% |
| Release | 2^20 | 1.10 | 1.05 | 4.65% |
| Release | 2^24 | 15.75 | 15.50 | 1.60% |
| Release | 2^28 | 268.90 | 243.40 | 9.96% |

*% Difference = |C − x86-64| / ((C + x86-64) / 2) × 100*

## Analysis

### Comparison by Kernel

| Kernel | Debug Mode | Release Mode | Likely Reason |
|---|---|---|---|
| **C Kernel** | Slower by a significant margin than x86-64 | Nearly as fast as x86-64 (e.g., 268.90 ms vs. 243.40 ms at 2^28) | In Debug mode, the compiler doesn't optimize, so `sdot` and `i` are reloaded from memory on every pass through the loop. In Release mode, the optimizer keeps them in registers. |
| **x86-64 Kernel** | Faster than C at every input size | Still slightly faster than C | NASM assembles it exactly as written, so its times barely change between modes. Its loop keeps everything in registers. |

### Comparison by Build Mode

| Build Mode | % Difference (C vs. x86-64) | Faster Kernel | Likely Reason |
|---|---|---|---|
| **Debug** | 115.60% – 119.98% | x86-64 (about 4× faster) | The unoptimized C loop moves its variables between memory and registers on every pass. Meanwhile, the x86-64 kernel keeps everything in registers, so it avoids the extra memory accesses that slow down the C kernel.  |
| **Release** | 1.60% – 9.96% | Almost equal | The optimized C loop becomes nearly identical to the hand-written assembly, and at large n both kernels are limited by how fast data can be read from RAM. The larger gap at 2^28 likely came from the C kernel's slower first runs, since it ran first. |

## Correctness Check

The result of the x86-64 kernel is compared with the C kernel using a relative tolerance:

`|cResult − asmResult| ≤ 1e-6 × |cResult|`

The correctness check uses a relative tolerance of 1e-6, comparing |cResult − asmResult| against 1e-6 × |cResult|, so the allowed difference scales with the size of the result. The use 1e-6 as the value for relative tolerance was recommended by Squassabia (2000) as a fixed absolute tolerance can be too strict for large values and too loose for small ones. 

**Note on 2^28.** Both kernels return sdot = 16,777,216, which is exactly 2^24. This is a limitation of single-precision `float`, which has a 24-bit mantissa. Once the running sum reaches 2^24, adding a product smaller than 1.0 rounds away to nothing, so the sum stops growing. Both kernels hit this limit in the same way, so the results still match.

## References

Squassabia, A. (2000, March 16). *Comparing floats: How to determine if floating quantities are close enough once a tolerance has been reached.* https://adtmag.com/articles/2000/03/16/comparing-floats-how-to-determine-if-floating-quantities-are-close-enough-once-a-tolerance-has-been.aspx
