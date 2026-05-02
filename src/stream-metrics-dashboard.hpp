/* StreamMetrics-Dashboard - Live analytics overlay
 * Copyright (c) 2026 Ramiro Silva - GPL-3.0
 */

#pragma once
#include <obs-module.h>
#include <vector>

#define PLUGIN_NAME "StreamMetrics-Dashboard"

struct metrics_data {
    int viewer_count;
    int follower_count;
    double bitrate;
    int fps;
    int dropped_frames;
    double cpu_usage;
    double memory_usage;
    uint64_t stream_start_time;
};

struct dashboard_settings {
    bool show_viewers;
    bool show_bitrate;
    bool show_fps;
    bool show_cpu;
    bool show_memory;
    bool show_duration;
    bool enable_graphs;
    int update_interval;
    char theme[32];
};

struct stream_dashboard_data {
    obs_source_t *source;
    dashboard_settings settings;
    metrics_data current_metrics;
    std::vector<metrics_data> history;
    pthread_mutex_t mutex;
    uint64_t last_update;
};

extern const char *smd_get_name(void*);
extern void *smd_create(obs_data_t*, obs_source_t*);
extern void smd_destroy(void*);
extern void smd_update(void*, obs_data_t*);
extern void smd_video_tick(void*, float);
extern void smd_video_render(void*, gs_effect_t*);
extern obs_properties_t *smd_properties(void*);
extern void smd_defaults(obs_data_t*);
