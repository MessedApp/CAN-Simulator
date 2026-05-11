
#include <expected>

#include "can_data.hpp"

enum class can_error {
	remote_frame_contains_data,
	data_length_mismatch,
};

std::expected<struct base_can_logical_frame, can_error> build_base_can_frame(
	fixed_length_bit_sequence_t<11> identifier, bool is_remote_frame,
	unsigned int length, std::vector<bool> data) {
}
