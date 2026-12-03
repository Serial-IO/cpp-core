export module cpp_core:serial;

export import :meta;
export import :error_callback;

// Serial operations
export import :serial_abort_read;
export import :serial_abort_write;
export import :serial_clear_buffer_in;
export import :serial_clear_buffer_out;
export import :serial_close;
export import :serial_wait_for_drain;
export import :serial_in_bytes_total;
export import :serial_in_bytes_waiting;
export import :serial_list_ports;
export import :serial_open;
export import :serial_out_bytes_total;
export import :serial_out_bytes_waiting;
export import :serial_read;
export import :serial_read_until_sequence;
export import :serial_set_error_callback;
export import :serial_set_event_callback;
export import :serial_set_read_callback;
export import :serial_set_write_callback;
export import :serial_write;

// Modem line control
export import :serial_get_cts;
export import :serial_get_dcd;
export import :serial_get_dsr;
export import :serial_get_ri;
export import :serial_set_dtr;
export import :serial_set_rts;

// Line-setting getters
export import :serial_get_baudrate;
export import :serial_get_data_bits;
export import :serial_get_flow_control;
export import :serial_get_parity;
export import :serial_get_stop_bits;

// Line-setting setters
export import :serial_set_baudrate;
export import :serial_set_data_bits;
export import :serial_set_flow_control;
export import :serial_set_parity;
export import :serial_set_stop_bits;

// Extended control
export import :serial_send_break;
