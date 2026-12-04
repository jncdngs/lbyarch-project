# lbyarch-project

## Execution Time Comparison and Analysis

## Program Output (C and x86-64)
| Debug Mode | Release Mode |
| :---: | :---: |
| <img width="436" height="406" alt="2026-12-03_16-00" src="https://github.com/user-attachments/assets/e9d73dc1-adff-4e6c-8363-83962d871e13" /> | <img width="436" height="406" alt="2026-12-03_15-58" src="https://github.com/user-attachments/assets/9b844ecc-e01b-476f-a2b8-db5f3b01b13b" /> |

## Analysis

In Debug mode, the assembly kernel is around 3-4x faster than the C kernel across all three vector sizes. In Release mode, the C kernel was slightly faster by around 0.5% across all three vector sizes. Moreover, assembly execution time in release mode stayed close to their debug values while C execution times dropped substantially.

## Video Demo
[LBYARCH Group 9 x86-to-C interface programming project demo](https://youtu.be/vEV9k-mkR7M)
