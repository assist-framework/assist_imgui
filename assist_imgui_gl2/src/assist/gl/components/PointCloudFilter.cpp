#include <assist/gl/components/PointCloudFilter.h>
#include <assist/core/ObjectFactory.h>


namespace assist::gl
{

    int PointCloudFilterClass = core::RegisterObject("PointCloudFilter")
            .add_task<PointCloudFilter>();

}
