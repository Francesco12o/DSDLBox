CC = gcc
OBJCOPY = objcopy

CFLAGS = -O2 -Wall -Wextra

TARGET = dsdlbox
SRC = src/dsdlbox.c
PAYLOAD = dosbox/usr/local/bin/dosbox
PAYLOAD_OBJ = src/dosbox_payload.o

all: $(TARGET)

$(PAYLOAD_OBJ): $(PAYLOAD)
	$(OBJCOPY) \
		-I binary \
		-O elf64-littleaarch64 \
		-B aarch64 \
		--rename-section .data=.rodata,alloc,load,readonly,data,contents \
		--redefine-sym _binary_dosbox_usr_local_bin_dosbox_start=_binary_dosbox_payload_start \
		--redefine-sym _binary_dosbox_usr_local_bin_dosbox_end=_binary_dosbox_payload_end \
		$(PAYLOAD) \
		$(PAYLOAD_OBJ)

$(TARGET): $(SRC) $(PAYLOAD_OBJ)
	$(CC) $(CFLAGS) \
		-o $(TARGET) \
		$(SRC) \
		$(PAYLOAD_OBJ)

clean:
	rm -f $(TARGET)
	rm -f $(PAYLOAD_OBJ)

rebuild: clean all

install: $(TARGET)
	install -m 755 $(TARGET) /usr/local/bin/dsdlbox

.PHONY: all clean rebuild install
