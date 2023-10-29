#pragma once

#include <memory>
#include <assist/core/Context.h>

namespace assist::visual {

class MainWindow;

class WindowBackend {
public:

    virtual std::pair<int,int> getWindowPos(MainWindow * mw) = 0;

    virtual std::pair<int,int> getWindowSize(MainWindow * mw) = 0;

    virtual std::string getWindowName(MainWindow * mw) = 0;

    virtual double getFrequency(MainWindow * mw) = 0;

    virtual void setWindowPos(MainWindow * mw, std::pair<int,int> pos) = 0;

    virtual void setWindowSize(MainWindow * mw, std::pair<int,int> size) = 0;

    virtual void setWindowName(MainWindow * mw, const std::string & name) = 0;

    virtual void setFrequency(MainWindow * mw, double f) = 0;


    virtual bool createWindow(MainWindow * mw,double f) = 0;

    virtual void closeApplication() = 0;

    virtual void getMainWindows(std::vector<MainWindow *> & mw) = 0;
};

}

