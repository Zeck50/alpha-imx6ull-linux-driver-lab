# 1 处理器运行模式

## 1.1 ARM运行模式
### 1.1.1 ARM V7
![ArmV7 特权模式](assets/images/armv7-modes.svg)

### 1.1.2 ARM V8 
#### 1.1.2.1 AArch32
![ArmV8 AArch32 特权模式](assets/images/armv8-aarch32-modes.svg)
#### 1.1.2.1 AArch64
![ArmV8 AArch64 特权模式](assets/images/armv8-aarch64-modes.svg)

| ARM特权模式         | 功能                                                   | 安全状态     | ArmV7<br>特权等级 | ArmV8 AArch32<br>特权等级 | ArmV8 AArch64<br>特权等级 |
| --------------- | ---------------------------------------------------- | -------- | ------------- | --------------------- | --------------------- |
| USR(User)       | 大多数应用程序运行的非特全模式                                      | 安全&非安全都有 | PL0           | EL0                   | EL0                   |
| FIQ             | FIQ中断异常发生时，进入此模式                                     | 安全&非安全都有 | PL1           | 非安全:EL1<br>安全:EL3     | EL1                   |
| IRQ             | IRQ中断异常发生时，进入此模式                                     | 安全&非安全都有 | PL1           | 非安全:EL1<br>安全:EL3     | EL1                   |
| SVC(Supervisor) | 复位，或者执行SVC指令时，进入此模式                                  | 安全&非安全都有 | PL1           | 非安全:EL1<br>安全:EL3     | EL1                   |
| ABT(Abort)      | 内存访问异常发生时，进入此模式                                      | 安全&非安全都有 | PL1           | 非安全:EL1<br>安全:EL3     | EL1                   |
| UND(Undef)      | 未定义指令执行异常发生时，进入此模式                                   | 安全&非安全都有 | PL1           | 非安全:EL1<br>安全:EL3     | EL1                   |
| SYS(System)     | 特权模式，和USR模式共享寄存器视图                                   | 安全&非安全都有 | PL1           | 非安全:EL1<br>安全:EL3     | EL1                   |
| HYP(Hyp)        | 虚拟化调用发生时，或者陷入虚拟化异常时，进入此模式                            | 仅非安全     | PL2           | EL2                   | EL2                   |
| MON(Monitor)    | 执行SMC指令，或者处理器发生了配置在安全世界的异常时，进入此模式。<br>用来切换安全状态和非安全状态 | 仅安全      | PL1           | EL3                   | EL3                   |

## 1.2 RISCV 运行模式
### 1.2.1 基础特权模式
![RISC-V 特权模式](assets/images/riscv-modes.svg)

### 1.2.2 虚拟化特权扩展模式
![RISC-V 虚拟化扩展特权模式](assets/images/riscv-hyperextend-modes.svg)

### 1.2.3 安全&非安全模式
![RISC-V 安全与非安全模式](assets/images/riscv-security-modes.svg)

# 2 寄存器

| 对比维度     | ARMv7-A        | ARMv8-A AArch64     | RISC-V                                |
| -------- | -------------- | ------------------- | ------------------------------------- |
| 通用寄存器    | R0～R15         | X0～X30              | x0～x31                                |
| 通用寄存器宽度  | 32 bit         | 64 bit              | RV32：32 bit；RV64：64 bit               |
| PC，程序计数器 | R15            | 独立 PC               | 独立 PC                                 |
| SP，栈指针   | R13            | SP_EL0～SP_EL3       | x2（sp）                                |
| LR，链接寄存器 | R14            | X30                 | x1（ra）                                |
| 状态寄存器    | CPSR / SPSR    | PSTATE / SPSR_ELx   | mstatus / sstatus 等 CSR               |
| 异常返回地址   | LR_mode        | ELR_ELx             | mepc / sepc 等                         |
| 寄存器银行化有无 | 有，较多           | AArch64 通用寄存器基本不银行化 | 通用寄存器不银行化                             |
| 特权状态组织方式 | Processor Mode | Exception Level     | Privilege Mode + Virtualization State |
| 系统寄存器访问  | CP15           | System Register     | CSR                                   |
| 虚拟化支持    | HYP / PL2      | EL2                 | H 扩展，HS/VS/VU                         |
| 浮点寄存器    | VFP / NEON     | V0～V31              | f0～f31（F/D 扩展）                        |
| 向量寄存器    | NEON 寄存器体系     | SIMD/FP 寄存器体系       | v0～v31（V 扩展）                          |


# 3 参考资料

1. RISC-V International. *The RISC-V Instruction Set Manual, Volume II: Privileged Architecture*. Version 20250508. [PDF](https://docs.riscv.org/reference/isa/v20250508/_attachments/riscv-privileged.pdf#page=165), p. 165. 访问日期：2026-12-02.
2. RISC-V International. *The RISC-V Instruction Set Manual, Volume II: Privileged Architecture*. Latest. [PDF](https://docs.riscv.org/reference/isa/_attachments/riscv-privileged.pdf#page=18), p. 18. 访问日期：2026-12-02.
3. Lineo Solutions. “RISC-Vについて学ぶ-後編”. *リネオブログ*, 2024-01-10. [文章](https://www.lineo.co.jp/blog/linux/risc-v-2.html). 访问日期：2026-12-02.