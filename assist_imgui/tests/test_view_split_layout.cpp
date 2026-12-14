// Standalone: c++ -std=c++17 -I../src test_view_split_layout.cpp -o /tmp/test_view_split_layout
#include <assist/visual/window/ViewSplitLayout.h>
#include <cassert>
#include <cmath>
#include <iostream>
#include <random>

using assist::visual::ViewSplitLayout;

int main() {
    ViewSplitLayout layout;
    assert(layout.count() == 1);
    assert(!layout.remove(0));
    assert(!layout.split(1, true));
    assert(layout.split(0, true));
    assert(layout.split(1, false));
    assert(layout.serialize() == "tree1:X(0.5,L,Y(0.5,L,L))");
    assert(layout.count() == 3);
    assert(layout.remove(1));
    assert(layout.serialize() == "tree1:X(0.5,L,L)");
    assert(layout.remove(0));
    assert(layout.count() == 1);
    assert(layout.restore("0.2,0.3,0.5"));
    assert(layout.count() == 3);
    assert(std::abs(layout.root.ratio - 0.2f) < 0.00001f);
    assert(std::abs(layout.root.second->ratio - 0.375f) < 0.00001f);
    const auto original = layout.serialize();
    for (const auto* invalid : {"tree1:X(0,L,L)", "tree1:Y(nan,L,L)", "tree1:X(1,L,L)",
                               "tree1:X(0.5,L)", "tree1:Lgarbage", "0.5,wat", "1,", "-1,2", ""}) {
        assert(!layout.restore(invalid));
        assert(layout.serialize() == original);
    }
    std::mt19937 random(42);
    for (int step = 0; step < 1000; ++step) {
        const auto count = layout.count();
        if (count < 50 && (count == 1 || random() % 2)) {
            assert(layout.split(random() % count, random() % 2));
            assert(layout.count() == count + 1);
        } else {
            assert(layout.remove(random() % count));
            assert(layout.count() == count - 1);
        }
        ViewSplitLayout restored;
        assert(restored.restore(layout.serialize()));
        assert(restored.count() == layout.count());
        assert(restored.serialize() == layout.serialize());
    }
    std::cout << "Split layout: nested axes, removal, legacy migration and 1000 round trips passed\n";
}
