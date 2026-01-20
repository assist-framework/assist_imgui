#include <assist/visual/custom_gui/CustomGUI/SchedulerInspector.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>

namespace assist::visual {

int SchedulerInspectorInt = CustomGUIFactory::RegisterClass()
.add<SchedulerInspector>("Gui for Scheduler Inspector");

}
