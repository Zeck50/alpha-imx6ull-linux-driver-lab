# 1 处理器运行模式

## 1.1 ARM运行模式
### 1.1.1 ARM V7v
~~~mermaid
block
	columns 1
	block
		columns 2
		block:NormalWorld["NormalWorld"]
			columns 1
			block:normalPl0["PL0(APPS)"]
				normalUsr["USR"]
			end
			block:normalPl1["PL1"]
				block:normalGuestOs["Guest OS"]
					normalFiq["FIQ"]
					normalIrq["IRQ"]
					normalSvc["SVC"]
					normalAbt["ABT"]
					normalUnd["UND"]
					normalSys["SYS"]
				end
			end
			block:normalPl2["PL2"]
				normalHyp["HYP"]
			end
		end
		block:SecurityWorld1["SecurityWorld"]
			columns 1
			block:secPl0["PL0(APPS)"]
				secUsr["USR"]
			end
			block:secPl11["PL1"]
				block:secGuestOs["Trusted OS"]
					secFiq["FIQ"]
					secIrq["IRQ"]
					secSvc["SVC"]
					secAbt["ABT"]
					secUnd["UND"]
					secSys["SYS"]
				end
			end
		end
	end
	block:SecurityWorld2["SecurityWorld"]
		block:secPl12["PL1"]
			columns 1
			secMon["Mon"]
		end
	end
	
	style secPl11 fill:#939,stroke:#333,stroke-width:4px
	style secPl12 fill:#939,stroke:#333,stroke-width:4px
~~~

### 1.1.2 ARM V8 
#### 1.1.2.1 AArch32
~~~mermaid
block
	columns 1
	block
		columns 2
		block:ree["REE"]
			columns 1
			block:normalEl0["EL0(APPS)"]
				normalUsr["USR"]
			end
			block:normalEl1["EL1"]
				block:normalGuestOs["Guest OS"]
					normalFiq["FIQ"]
					normalIrq["IRQ"]
					normalSvc["SVC"]
					normalAbt["ABT"]
					normalUnd["UND"]
					normalSys["SYS"]
				end
			end
			block:normalEl2["EL2"]
				normalHyp["HYP"]
			end
		end
		block:tee["TEE"]
			columns 1
			block:secEl0["EL0(APPS)"]
				secUsr["USR"]
			end
			block:secEl11["EL3"]
				block:secGuestOs["Trusted OS"]
					secFiq["FIQ"]
					secIrq["IRQ"]
					secSvc["SVC"]
					secAbt["ABT"]
					secUnd["UND"]
					secSys["SYS"]
				end
			end
		end
	end
	block:tee2["TEE"]
		block:secEl3["EL3"]
			secMon["Mon"]
		end
	end
	
	style secEl11 fill:#939,stroke:#333,stroke-width:4px
	style secEl3 fill:#939,stroke:#333,stroke-width:4px
~~~
#### 1.1.2.1 AArch64
~~~mermaid
block
	columns 1
	block
		columns 2
		block:ree["REE"]
			columns 1
			block:normalEl0["EL0(APPS)"]
				normalUsr["USR"]
			end
			block:normalEl1["EL1"]
				block:normalGuestOs["Guest OS"]
					normalFiq["FIQ"]
					normalIrq["IRQ"]
					normalSvc["SVC"]
					normalAbt["ABT"]
					normalUnd["UND"]
					normalSys["SYS"]
				end
			end
			block:normalEl2["EL2"]
				normalHyp["HYP"]
			end
		end
		block:tee["TEE"]
			columns 1
			block:secEl0["EL0(APPS)"]
				secUsr["USR"]
			end
			block:secEl11["EL1"]
				block:secGuestOs["Trusted OS"]
					secFiq["FIQ"]
					secIrq["IRQ"]
					secSvc["SVC"]
					secAbt["ABT"]
					secUnd["UND"]
					secSys["SYS"]
				end
			end
		end
	end
	block:tee2["TEE"]
		block:secEl3["EL3"]
			secMon["Mon"]
		end
	end
	
	style secEl3 fill:#939,stroke:#333,stroke-width:4px
~~~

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
~~~mermaid
block
	columns 1
	block:u["User Mode"]
		columns 3
		shell
		应用程序
		用户进程
	end
	block:s["Supervisor Mode"]
		columns 3
		LinuxKernel
	    进程管理
	    虚拟内存管理
		系统调用处理
	end
	block:m["Machine Mode"]
		columns 3
		OpenSBI
	    硬件初始化
	    机器级中断与异常处理
	end
	
	u--"Trap"-->s
	s--"sret"-->u
	s--"Trap"-->m
	m--"mret"-->s
~~~


### 1.2.2 虚拟化特权扩展模式
~~~mermaid
block
	columns 1
	block
		columns 3
		block:virtualizedWorld["Virtualized World"]
			columns 1
			block:vuMode["VU-Mode"]
				columns 1
				GuestApplications["Guest Apps"]
			end
			block:vsMode["VS-Mode"]
				columns 1
				GuestOsKernel["Guest Kernel"]
			end
		end
		space:1
		block:hostWorld["Host/Hypervisor World"]
			columns 1
			block:uMode["U-Mode"]
				columns 1
				HostApplications["Host Apps"]
			end
			block:hsMode["HS-Mode"]
				columns 1
				HostKernel["Host Kernel/Hypervisor(SEE)"]
			end
		end
	end
	
	block:mMode["M-Mode"]
		columns 1
		PlarformRuntimeFriware["Plarform Runtime Friware(SEE)"]
	end
	
	GuestApplications--"ABI"-->GuestOsKernel
	GuestOsKernel--"VM Exit/Trap"-->HostKernel
	HostKernel--"进入/调度"-->GuestOsKernel
	HostKernel--"SBI"-->PlarformRuntimeFriware
	HostApplications--"SBI"-->HostKernel
	
~~~

### 1.2.3 安全&非安全模式
~~~mermaid
block
	columns 1
	block
		columns 2
		block:normalWorld["Normal World"]
			columns 1
			block:normalWorldUMode["U-mode"]
				columns 1
				HostApplication["Host Application"]
			end
			block:normalWorldSMode["S-mode"]
				columns 1
				HostOS["Host OS"]
			end
		end
		block:secureWorld["Secure World"]
			columns 1
			block:secureWorldUMode["U-mode"]
				columns 1
				TrustedApplication["Trusted Application"]
			end
			block:secureWorldSMode["S-mode"]
				columns 1
				TrustedRuntime["Trusted Runtime"]
			end
		end
	end
	block
		columns 1
		block:mmode["M-mode"]
		columns 1
			KeystoneSecureMonitor["Keystone Secure Monitor"]
		end
	end
	
	HostApplication--"ABI"-->HostOS
	secureWorldUMode--"ABI"-->TrustedRuntime
	HostOS--"SBI"-->KeystoneSecureMonitor
	TrustedRuntime--"SBI"-->KeystoneSecureMonitor
~~~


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


参考资料：
https://docs.riscv.org/reference/isa/v20250508/_attachments/riscv-privileged.pdf?utm_source=chatgpt.com#page=165
https://docs.riscv.org/reference/isa/_attachments/riscv-privileged.pdf?utm_source=chatgpt.com#page=18
https://www.lineo.co.jp/blog/linux/risc-v-2.html?utm_source=chatgpt.com