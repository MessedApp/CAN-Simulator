

OUTPUT_DIR = output
objects = $(OUTPUT_DIR)/packet_builder.o

.PHONY: all clean

all: $(OUTPUT_DIR)/packet_builder.o

clean:
	rm -r output

$(OUTPUT_DIR):
	mkdir $@

$(OUTPUT_DIR)/packet_builder.o: packet_builder.cpp can_data.hpp $(OUTPUT_DIR)
	$(CXX) $< -o $@

