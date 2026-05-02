#include "stream-metrics-dashboard.hpp"
#include "metrics-collector.hpp"
#include "dashboard-renderer.hpp"
#include "data-exporter.hpp"

static const char *smd_strings[] = {
    "StreamMetrics-Dashboard", "Live analytics overlay with real-time metrics",
    "Show Viewers", "Show Bitrate", "Show FPS", "Show CPU", "Show Memory",
    "Show Duration", "Enable Graphs", "Update Interval (ms)", "Theme",
    "Dark", "Light", "Minimal", nullptr
};

const char *smd_get_name(void*) { return "StreamMetrics-Dashboard"; }

void *smd_create(obs_data_t *s, obs_source_t *src) {
    auto data = new stream_dashboard_data();
    data->source = src;
    data->settings.show_viewers = true;
    data->settings.show_bitrate = true;
    data->settings.show_fps = true;
    data->settings.show_cpu = false;
    data->settings.show_memory = false;
    data->settings.show_duration = true;
    data->settings.enable_graphs = true;
    data->settings.update_interval = 1000;
    strcpy(data->settings.theme, "dark");
    data->last_update = 0;
    pthread_mutex_init(&data->mutex, nullptr);
    smd_update(data, s);
    return data;
}

void smd_destroy(void *p) {
    auto data = (stream_dashboard_data*)p;
    pthread_mutex_destroy(&data->mutex);
    delete data;
}

void smd_update(void *p, obs_data_t *s) {
    auto data = (stream_dashboard_data*)p;
    pthread_mutex_lock(&data->mutex);
    data->settings.show_viewers = obs_data_get_bool(s, "show_viewers");
    data->settings.show_bitrate = obs_data_get_bool(s, "show_bitrate");
    data->settings.show_fps = obs_data_get_bool(s, "show_fps");
    data->settings.show_cpu = obs_data_get_bool(s, "show_cpu");
    data->settings.show_memory = obs_data_get_bool(s, "show_memory");
    data->settings.show_duration = obs_data_get_bool(s, "show_duration");
    data->settings.enable_graphs = obs_data_get_bool(s, "enable_graphs");
    data->settings.update_interval = obs_data_get_int(s, "update_interval");
    strncpy(data->settings.theme, obs_data_get_string(s, "theme"), 31);
    pthread_mutex_unlock(&data->mutex);
}

void smd_video_tick(void *p, float seconds) {
    auto data = (stream_dashboard_data*)p;
    uint64_t now = os_gettime_ns();

    if (now - data->last_update > (uint64_t)(data->settings.update_interval * 1000000ULL)) {
        pthread_mutex_lock(&data->mutex);
        collect_metrics(data);
        data->history.push_back(data->current_metrics);
        if (data->history.size() > 300) data->history.erase(data->history.begin());
        data->last_update = now;
        pthread_mutex_unlock(&data->mutex);
    }
}

void smd_video_render(void *p, gs_effect_t*) {
    auto data = (stream_dashboard_data*)p;
    pthread_mutex_lock(&data->mutex);
    render_dashboard(data);
    pthread_mutex_unlock(&data->mutex);
}

obs_properties_t *smd_properties(void*) {
    auto props = obs_properties_create();
    obs_properties_add_bool(props, "show_viewers", "Show Viewers");
    obs_properties_add_bool(props, "show_bitrate", "Show Bitrate");
    obs_properties_add_bool(props, "show_fps", "Show FPS");
    obs_properties_add_bool(props, "show_cpu", "Show CPU");
    obs_properties_add_bool(props, "show_memory", "Show Memory");
    obs_properties_add_bool(props, "show_duration", "Show Duration");
    obs_properties_add_bool(props, "enable_graphs", "Enable Graphs");
    obs_properties_add_int(props, "update_interval", "Update Interval (ms)", 100, 10000, 100);

    auto theme = obs_properties_add_list(props, "theme", "Theme",
        OBS_COMBO_TYPE_LIST, OBS_COMBO_FORMAT_STRING);
    obs_property_list_add_string(theme, "Dark", "dark");
    obs_property_list_add_string(theme, "Light", "light");
    obs_property_list_add_string(theme, "Minimal", "minimal");

    return props;
}

void smd_defaults(obs_data_t *s) {
    obs_data_set_default_bool(s, "show_viewers", true);
    obs_data_set_default_bool(s, "show_bitrate", true);
    obs_data_set_default_bool(s, "show_fps", true);
    obs_data_set_default_bool(s, "show_cpu", false);
    obs_data_set_default_bool(s, "show_memory", false);
    obs_data_set_default_bool(s, "show_duration", true);
    obs_data_set_default_bool(s, "enable_graphs", true);
    obs_data_set_default_int(s, "update_interval", 1000);
    obs_data_set_default_string(s, "theme", "dark");
}

bool obs_module_load(void) {
    struct obs_source_info info = {};
    info.id = "stream_metrics_dashboard_source";
    info.type = OBS_SOURCE_TYPE_INPUT;
    info.output_flags = OBS_SOURCE_VIDEO;
    info.get_name = smd_get_name;
    info.create = smd_create;
    info.destroy = smd_destroy;
    info.update = smd_update;
    info.video_tick = smd_video_tick;
    info.video_render = smd_video_render;
    info.get_properties = smd_properties;
    info.get_defaults = smd_defaults;
    obs_register_source(&info);
    return true;
}

void obs_module_unload(void) {}
const char *obs_module_name(void) { return "StreamMetrics-Dashboard"; }
const char *obs_module_description(void) { return "Live analytics overlay"; }

OBS_DECLARE_MODULE()
OBS_MODULE_USE_DEFAULT_LOCALE("StreamMetricsDashboard", "en-US")
