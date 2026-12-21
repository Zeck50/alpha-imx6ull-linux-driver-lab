.PHONY:all clean print

TARGET       := obj/clk
 
COMPILER     :=arm-linux-gnueabihf-
GCC          :=$(COMPILER)gcc
LD           :=$(COMPILER)ld
OBJCOPY      :=$(COMPILER)objcopy
OBJDUMP      :=$(COMPILER)objdump
OBJDIR       :=obj

LIBPATH:= -lgcc -L /usr/local/arm/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabihf/lib/gcc/arm-linux-gnueabihf/4.9.4

INCDIRS      := include/ \
				include/common/ \
				include/common/stdio/ \
				include/sdk/ \
				include/bsp/clk/ \
				include/bsp/gpio/ \
				include/bsp/uart/ \
				include/driver/beep \
				include/driver/key \
				include/driver/led \
				include/dfx/log

SRCDIRS      := startup/ \
				src/ \
				src/bsp/clk/ \
				src/bsp/gpio/ \
				src/bsp/uart/ \
				src/driver/beep/ \
				src/driver/key/ \
				src/driver/led/ \
				src/dfx/log \
				src/common \
				src/common/stdio \
				src/clk/ \
				src/sdk

INCLUDE      :=$(patsubst %, -I %, $(INCDIRS))
SFILES       :=$(foreach dir, $(SRCDIRS), $(wildcard $(dir)/*.S))
CFILES       :=$(foreach dir, $(SRCDIRS), $(wildcard $(dir)/*.c))

SFILESNDR    :=$(notdir $(SFILES))
CFILESNDR    :=$(notdir $(CFILES))

SOBJS        :=$(patsubst %.S, obj/%.o, $(SFILESNDR))
COBJS        :=$(patsubst %.c, obj/%.o, $(CFILESNDR))
OBJS         :=$(SOBJS) $(COBJS)


all: $(TARGET).bin

$(OBJDIR):
	mkdir -p $@

$(TARGET).bin:$(OBJS) | $(OBJDIR)
	$(LD)      -Tlinker/imx6ull.lds -o $(TARGET).elf $(OBJS) $(LIBPATH)
	$(OBJCOPY) -O binary -S $(TARGET).elf $(TARGET).bin
	$(OBJDUMP) -D -m arm $(TARGET).elf > $(TARGET).dis

vpath %.S $(SRCDIRS)

$(SOBJS):obj/%.o:%.S | $(OBJDIR)
	$(GCC) -Wall -c -fno-builtin -O2 $(INCLUDE) -o $@ $<

vpath %.c $(SRCDIRS)

$(COBJS):obj/%.o:%.c | $(OBJDIR)
	$(GCC) -Wall -c -fno-builtin -Wa,-mimplicit-it=thumb -DNDEBUG -O2 $(INCLUDE) -o $@ $<

clean:
	rm -rf $(OBJDIR)

print:
	@echo "TARGET = $(TARGET)"
	@echo "SFILES = $(SFILES)"
	@echo "CFILES = $(CFILES)"
	@echo "SOBJS  = $(SOBJS)"
	@echo "COBJS  = $(COBJS)"
	@echo "OBJS   = $(OBJS)"
	@echo "OBJDIR = $(OBJDIR)"