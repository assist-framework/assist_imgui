#pragma once

#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/core/type/Vec.h>


namespace assist::gl {


class PointCloudFilter : public core::TaskNode {
public:

    core::DataLinkIn<std::vector<Vector3>> d_inputPointCloud;
    core::DataLinkOut<std::vector<Vector3>> d_filteredPointCloud;

    Params<bool> d_bypass;
    Params<Vec3d> d_centerPoint;
    Params<double> d_distance;

    PointCloudFilter()
        : d_inputPointCloud(initLink(&d_inputPointCloud, "d_inputPointCloud",  "d_inputPointCloud"))
        , d_filteredPointCloud(initLink(&d_filteredPointCloud, "d_filteredPointCloud",  "d_filteredPointCloud"))
        , d_bypass(initParams(&d_bypass, false, "bypass", "bypass"))
        , d_centerPoint(initParams(&d_centerPoint, Vec3d(0,0,0), "centerPoint", "centerPoint"))
        , d_distance(initParams(&d_distance,0.01,"distance","distance"))
    {

        installTask("Filter Point Cloud", [this](core::TaskEvent*) { execute(); })
        .addRequirements(core::TaskRequirement_Connected::create({&d_inputPointCloud,&d_filteredPointCloud}))
        .addInputs(core::TaskInput_OnModification::create({&d_inputPointCloud,&d_bypass,&d_centerPoint,&d_distance}));

//        d_bypass.addCallback(std::bind(&PointCloudFilter::execute,this));
//        d_centerPoint.addCallback(std::bind(&PointCloudFilter::execute,this));
//        d_distance.addCallback(std::bind(&PointCloudFilter::execute,this));
    }

    virtual void execute()
    {
        if (!d_bypass.getValue())
            d_filteredPointCloud.setValue(d_inputPointCloud.getValue());
        else {

            double d = d_distance.getValue();
            int size = d_inputPointCloud.getValue().size();

            for (int i=0; i<size; i++) {
                Vector3 diff = d_centerPoint.getValue() - d_inputPointCloud.getValue().at(i);
                if (abs(diff.x()) >= d || abs(diff.y()) >= d  || abs(diff.z()) >= d) {
                    d_filteredPointCloud.beginEdit().push_back(d_inputPointCloud.getValue().at(i));
                }
            }

        }
    }


};

}
