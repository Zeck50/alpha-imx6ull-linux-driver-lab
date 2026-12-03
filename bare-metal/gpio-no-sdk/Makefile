.PHONY:all clean print

TARGET       := obj/gpio-no-sdk
 
COMPILER     :=arm-linux-gnueabihf-
GCC          :=$(COMPILER)gcc
LD           :=$(COMPILER)ld
OBJCOPY      :=$(COMPILER)objcopy
OBJDUMP      :=$(COMPILER)objdump
OBJDIR       :=obj

INCDIRS      := -I include/clk/ \
				-I include/gpio/ \
				-I include/platform/

SRCDIRS      := startup/ \
				src/ \
				src/clk/ \
				src/gpio/

INCLUDE      :=$(patsubst %, -I %, $(INCDIRS))
SFILES       :=$(foreach dir, $(SRCDIRS), $(wildcard $(dir)*.S))
CFILES       :=$(foreach dir, $(SRCDIRS), $(wildcard $(dir)*.c))

SFILESNDR    :=$(notdir $(SFILES))
CFILESNDR    :=$(notdir $(CFILES))

SOBJS        :=$(patsubst %.S, obj/%.o, $(SFILESNDR))
COBJS        :=$(patsubst %.c, obj/%.o, $(CFILESNDR))
OBJS         :=$(SOBJS) $(COBJS)

all: $(TARGET).bin

$(OBJDIR):
	mkdir -p $@

$(TARGET).bin:$(OBJS) | $(OBJDIR)
	$(LD)      -Tlinker/imx6ull.lds -o $(TARGET).elf $(OBJS)
	$(OBJCOPY) -O binary -S $(TARGET).elf $(TARGET).bin
	$(OBJDUMP) -D -m arm $(TARGET).elf > $(TARGET).dis

$(SOBJS):obj/%.o:startup/%.S | $(OBJDIR)
	$(GCC) -Wall -nostdlib -c -O2 $(INCLUDE) -o $@ $<

vpath %.c $(SRCDIRS)

$(COBJS):obj/%.o:%.c | $(OBJDIR)
	$(GCC) -Wall -nostdlib -c -O2 $(INCLUDE) -o $@ $<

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