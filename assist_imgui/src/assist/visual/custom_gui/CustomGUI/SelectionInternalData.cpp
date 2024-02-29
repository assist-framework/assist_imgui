#include <assist/visual/custom_gui/CustomGUI/SelectionInternalData.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>

namespace assist::visual {

int InternalDataViewerInt = CustomGUIFactory::RegisterClass()
.add<InternalDataViewer>("InternalDataViewer");

}
