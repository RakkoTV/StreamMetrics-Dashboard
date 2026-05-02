#pragma once
#include "stream-metrics-dashboard.hpp"

extern "C" {
    void collect_metrics(stream_dashboard_data *data);
}
