#include <implot.h>

namespace implot {

static const bool pluginRegistered = [] {     ImPlot::CreateContext();     return true; }();

}
