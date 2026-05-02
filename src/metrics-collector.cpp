#include "metrics-collector.hpp"

extern "C" {
    void collect_metrics(stream_dashboard_data *data) {
        if (!data) return;

        // Collect OBS stats
        obs_output_t *output = obs_frontend_get_streaming_output();
        if (output) {
            data->current_metrics.bitrate = obs_output_get_connect_time(output);
            data->current_metrics.dropped_frames = obs_output_get_frames_dropped(output);
        }

        // Collect system stats
        data->current_metrics.cpu_usage = 0.0;  // Would use system APIs
        data->current_metrics.memory_usage = 0.0;

        // Platform-specific viewer count would go here
        data->current_metrics.viewer_count = 0;
    }
}
