"""Print proposed Task 1 budgets. These calculations are not hardware tests."""

import json
import math

REFERENCE_VOLTS = 3.3
EXCITATION_HZ = 1_000
EXCITATION_BIAS_VOLTS = 1.65
EXCITATION_PEAK_VOLTS = 1.10
FCY_HZ = 16_000_000
PWM_CARRIER_HZ = 125_000
PWM_PERIOD_COUNTS = FCY_HZ // PWM_CARRIER_HZ
PWM_LUT_ENTRIES = PWM_CARRIER_HZ // EXCITATION_HZ


def main():
    fcy_hz = FCY_HZ
    carrier_hz = PWM_CARRIER_HZ
    channel_rate_hz = 16_000
    samples = 64
    lut_entries = carrier_hz // EXCITATION_HZ
    duty_counts = [
        round(
            ((EXCITATION_BIAS_VOLTS + EXCITATION_PEAK_VOLTS
              * math.sin(2 * math.pi * i / lut_entries)) / REFERENCE_VOLTS)
            * (fcy_hz // carrier_hz)
        )
        for i in range(lut_entries)
    ]
    raw_buffers = 2 * 2 * samples * 2
    reference_vectors = 2 * samples * 4
    pwm_lut = lut_entries * 2
    display_row = 240 * 2
    planned_buffers = raw_buffers + reference_vectors + pwm_lut + display_row
    result = {
        "evidence": "Calculated proposals only; FCY and timing need bench verification",
        "excitation": {
            "waveform": "sine",
            "frequency_hz": EXCITATION_HZ,
            "bias_volts": EXCITATION_BIAS_VOLTS,
            "peak_volts": EXCITATION_PEAK_VOLTS,
            "peak_to_peak_volts": 2 * EXCITATION_PEAK_VOLTS,
            "minimum_volts": EXCITATION_BIAS_VOLTS - EXCITATION_PEAK_VOLTS,
            "maximum_volts": EXCITATION_BIAS_VOLTS + EXCITATION_PEAK_VOLTS,
        },
        "pwm": {
            "timer_prescaler": 1,
            "PR2": fcy_hz // carrier_hz - 1,
            "period_us": 1_000_000 / carrier_hz,
            "instruction_cycles_per_period": fcy_hz // carrier_hz,
            "lut_entries": lut_entries,
            "duty_counts_min_max": [min(duty_counts), max(duty_counts)],
            "duty_percent_min_max": [
                min(duty_counts) * carrier_hz / fcy_hz * 100,
                max(duty_counts) * carrier_hz / fcy_hz * 100,
            ],
        },
        "candidate_sampling": {
            "samples_per_channel": samples,
            "channel_rate_hz": channel_rate_hz,
            "selected_pair_conversion_rate_hz": 2 * channel_rate_hz,
            "frame_ms": samples / channel_rate_hz * 1_000,
            "cycles_per_frame": EXCITATION_HZ * samples / channel_rate_hz,
            "timer_counts_per_channel_period": fcy_hz // channel_rate_hz,
            "candidate_PR3": fcy_hz // channel_rate_hz - 1,
            "phase_error_for_current_sample_8us_later_deg": 360 * EXCITATION_HZ * 8e-6,
            "six_channels_64_samples_each_per_1ms_conversions_per_s": 6 * 64 * EXCITATION_HZ,
            "six_channels_128_samples_each_per_1ms_conversions_per_s": 6 * 128 * EXCITATION_HZ,
        },
        "buffer_bytes": {
            "two_channels_two_raw_frames_uint16": raw_buffers,
            "two_reference_vectors_float32": reference_vectors,
            "pwm_lut_uint16": pwm_lut,
            "one_RGB565_display_row": display_row,
            "planned_buffers_total": planned_buffers,
            "remaining_of_8192_before_other_globals_and_stack": 8192 - planned_buffers,
            "full_RGB565_framebuffer": 240 * 240 * 2,
        },
        "divider_source_ohms": {
            "two_10k": 10_000 / 2,
            "two_2k2": 2_200 / 2,
            "two_2k2_plus_1k_series": 2_200 / 2 + 1_000,
        },
    }
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
