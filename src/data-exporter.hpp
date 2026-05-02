#pragma once
#include "stream-metrics-dashboard.hpp"

extern "C" {
    void export_to_csv(stream_dashboard_data *data, const char *filepath);
    void export_to_json(stream_dashboard_data *data, const char *filepath);
}
