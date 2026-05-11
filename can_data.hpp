
#include <bitset>
#include <vector>

/* Would be a 'using', but can't do it without passing in the size as the template parameter. */
#define fixed_length_bit_sequence_t std::bitset
using variable_length_bit_sequence_t = std::vector<bool>;

/* Separating a logical frame, which doesn't include bit stuffing, and a transmitted frame which does. */

enum BitDominance : bool { DOMINANT_BIT = false, RECESSIVE_BIT = true };
enum RemoteFrame : bool { DATA_FRAME = DOMINANT_BIT, REMOTE_FRAME = RECESSIVE_BIT };
enum IdentifierSize : bool { BASELINE_11_BIT_ID = DOMINANT_BIT, EXTENDED_29_BIT_ID = RECESSIVE_BIT };

struct post_data_fields {
	fixed_length_bit_sequence_t<15> crc;
	bool crc_delimiter = RECESSIVE_BIT;
	/* When transmitting, a receiver may send a dominant bit. */
	bool ack_slot = RECESSIVE_BIT;
	bool ack_delimiter = RECESSIVE_BIT;
	fixed_length_bit_sequence_t<7> end_of_frame = fixed_length_bit_sequence_t<7> { 0b1111111 };
	fixed_length_bit_sequence_t<3> inter_frame_spacing = fixed_length_bit_sequence_t<3> { 0b111 };
};

struct can_data_fields {
	fixed_length_bit_sequence_t<4> data_length_code;
	variable_length_bit_sequence_t data_field;
};

/* Ideally, there would be common base classes that both the base CAN frame and the extended CAN frame
 * would inherit from to avoid re-using some of the functionality, but filling those base classes may
 * require context from the inheriting classes, such as whether the frame is a remote frame or not
 * to know whether the data length code should reflect that of the currently-sent message (or whether
 * the data itself should be of length 0) and how to compute the CRC. */

struct base_can_logical_frame {
	bool start_of_frame = DOMINANT_BIT;
	fixed_length_bit_sequence_t<11> identifier;
	bool remote_transmission_request;
	bool identifier_extension_bit = DOMINANT_BIT;
	bool reserved_bit = DOMINANT_BIT;
	struct can_data_fields data;
	struct post_data_fields frame_finish;
};

struct extended_can_logical_frame {
	bool start_of_frame = DOMINANT_BIT;
	fixed_length_bit_sequence_t<11> identifier_upper_bits;
	bool substitute_remote_request = RECESSIVE_BIT;
	bool identifier_extension_bit = RECESSIVE_BIT;
	fixed_length_bit_sequence_t<18> identifier_lower_bits;
	bool remote_transmission_request;
	fixed_length_bit_sequence_t<2> reserved_bits = fixed_length_bit_sequence_t<2> { 0b00 };
	struct can_data_fields data;
	struct post_data_fields frame_finish;
};

