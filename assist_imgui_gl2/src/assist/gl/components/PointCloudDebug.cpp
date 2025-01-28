#include <assist/gl/visual/VisualFactory.h>
#include <assist/gl/components/PointCloudDebug.h>

namespace assist::gl {

int pointCloudDebugClass = core::RegisterObject("")
.add_task<PointCloudDebug<std::vector<Vec3d> > >();


int pointCloudDebugVisualClass = gl::VisualFactory::RegisterClass()
.add_gl<PointCloudDebug<std::vector<Vec3d> >,PointCloudDebug<std::vector<Vec3d> >::VisualModel>();

}
