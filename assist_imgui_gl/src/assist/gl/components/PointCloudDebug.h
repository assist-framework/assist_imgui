#pragma once

#include <assist/gl/visual/VisualModel.h>
#include <assist/core/type/Vec.h>
#include <assist/gl/visual/DrawTool.h>
#include <assist/gl/camera/BaseCamera.h>

namespace assist::gl {


template<class VecT>
class PointCloudDebug : public core::TaskNode {
public:

    class VisualModel : public gl::VisualModel<PointCloudDebug<VecT> > {

        void computeBBox(assist::gl::BoundingBox & bbx) override {
            if(!this->getThis()->d_data.isConnected()) return;

            auto & point_cloud = this->getThis()->d_data.getValue();
            for (unsigned i = 0; i < point_cloud.size(); i++){
                bbx.include(point_cloud[i]);
            }
        }

        void draw(const DisplayFlag * /*c*/) override {
            if(!this->getThis()->d_data.isConnected()) return;

            auto & point_cloud = this->getThis()->d_data.getValue();
            DrawTool draw_tool;
            const double radius = this->getThis()->d_scale.getValue();
            for (unsigned i = 0; i < point_cloud.size(); i++){
                draw_tool.drawSphere(point_cloud[i], radius, this->getThis()->d_color.getValue());
        //            std::cout << "PointCloudDebug " << i << ": " << point_cloud[i] << std::endl;

                if(this->getThis()->d_show_indices.getValue()) {
                    std::string txt = std::to_string(i);
                    draw_tool.draw3DText(point_cloud[i], radius*10, Vec4f(1,0,0,0), txt.c_str());
                }
            }
        }
    };

    DataLinkIn<VecT> d_data;
    core::Params<double> d_scale;
    core::Params<Vec4f> d_color;
    core::Params<bool> d_show_indices;

    PointCloudDebug()
    : d_data(initLink(&d_data, "data",  "Link to data"))
    , d_scale(initParams(&d_scale , 0.01, "scale",  "Visual Params"))
    , d_color(initParams(&d_color , Vec4f(1,0,0,1), "color",  "Visual Params"))
    , d_show_indices(initParams(&d_show_indices , false, "show_indices",  "Visual Params"))
    {}



};



}


