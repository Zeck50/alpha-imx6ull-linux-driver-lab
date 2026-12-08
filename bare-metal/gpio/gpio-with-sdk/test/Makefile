TARGET = test_runner
CC = gcc
CFLAGS = -Wall -DTEST -DUNITY_FIXTURE_NO_EXTRAS -DLEVEL_COLOR_ENABLE

INCDIRS   :=  include/unity \
		     include/mock/sdk \
		     include/unity \
			 include/log \
			 ../include/sdk \
			 ../include/driver/beep \
			 ../include/driver/key \
			 ../include/driver/led \
			 ../include/bsp/clk \
			 ../include/bsp/gpio \
			 ../include/common \
			 ../include/dfx/log

SRCDIRS   := src/testcase  \
		     src/unity  \
			 src/mock/clk \
			 src/log \
			 ../src/sdk \
             ../src/driver/beep \
             ../src/driver/key \
             ../src/driver/led \
             ../src/bsp/gpio \
			 ../src/dfx/log


SRCFILES  := $(foreach dir, $(SRCDIRS), $(wildcard $(dir)/*.c))
INCFILES  := $(foreach dir, $(INCDIRS), $(wildcard $(dir)/*.h))

INCLUDE      :=$(patsubst %, -I %, $(INCDIRS))

$(TARGET): $(SRCFILES)
	$(CC) $(CFLAGS) $(INCLUDE) $^ -o $@
	./$(TARGET) -v

clean:
	rm -f $(TARGET)