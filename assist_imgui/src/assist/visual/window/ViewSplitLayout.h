#pragma once

#include <cmath>
#include <iomanip>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

namespace assist::visual {

// Binary spatial layout. Pane numbers follow the leaves from left to right,
// top to bottom; GUI ownership stays in ImguiWindow, not in this tree.
class ViewSplitLayout {
public:
    struct Node {
        bool sideBySide = true;
        float ratio = 0.5f;
        std::unique_ptr<Node> first, second;
        bool leaf() const { return !first; }
        std::size_t count() const {
            return leaf() ? 1 : first->count() + second->count();
        }
    };

    Node root;
    std::size_t count() const { return root.count(); }
    void reset() { root = Node{}; }

    bool split(std::size_t pane, bool sideBySide) {
        Node* node = find(root, pane);
        if (!node) return false;
        node->sideBySide = sideBySide;
        node->first = std::make_unique<Node>();
        node->second = std::make_unique<Node>();
        return true;
    }

    bool remove(std::size_t pane) {
        return pane < count() && !root.leaf() && remove(root, pane);
    }

    std::string serialize() const {
        std::ostringstream stream;
        stream << "tree1:" << std::setprecision(9);
        write(stream, root);
        return stream.str();
    }

    bool restore(const std::string& value) {
        if (value.empty()) return false;
        Node parsed;
        if (value.compare(0, 6, "tree1:") == 0) {
            std::istringstream stream(value.substr(6));
            std::size_t leaves = 0;
            if (!read(stream, parsed, 0, leaves) || stream.peek() != EOF) return false;
        } else {
            // Legacy layouts were a comma-separated list of column weights.
            std::istringstream stream(value);
            std::string part;
            std::vector<float> weights;
            while (std::getline(stream, part, ',')) {
                try {
                    std::size_t used = 0;
                    const float weight = std::stof(part, &used);
                    if (used != part.size() || !std::isfinite(weight) || weight <= 0) return false;
                    weights.push_back(weight);
                } catch (...) { return false; }
            }
            if (weights.empty() || weights.size() > 128 || value.back() == ',') return false;
            double remaining = 0;
            for (float weight : weights) remaining += weight;
            Node* node = &parsed;
            for (std::size_t i = 0; i + 1 < weights.size(); ++i) {
                node->ratio = static_cast<float>(weights[i] / remaining);
                node->first = std::make_unique<Node>();
                node->second = std::make_unique<Node>();
                remaining -= weights[i];
                node = node->second.get();
            }
        }
        root = std::move(parsed);
        return true;
    }

private:
    static Node* find(Node& node, std::size_t pane) {
        if (node.leaf()) return pane == 0 ? &node : nullptr;
        const auto firstCount = node.first->count();
        return pane < firstCount ? find(*node.first, pane) : find(*node.second, pane - firstCount);
    }

    static bool remove(Node& node, std::size_t pane) {
        const auto firstCount = node.first->count();
        const bool inFirst = pane < firstCount;
        auto& child = inFirst ? node.first : node.second;
        if (!child->leaf()) return remove(*child, inFirst ? pane : pane - firstCount);
        auto survivor = std::move(inFirst ? node.second : node.first);
        node = std::move(*survivor);
        return true;
    }

    static void write(std::ostream& out, const Node& node) {
        if (node.leaf()) { out << 'L'; return; }
        out << (node.sideBySide ? 'X' : 'Y') << '(' << node.ratio << ',';
        write(out, *node.first);
        out << ',';
        write(out, *node.second);
        out << ')';
    }

    static bool read(std::istream& in, Node& node, unsigned depth, std::size_t& leaves) {
        if (depth > 128) return false;
        const int type = in.get();
        if (type == 'L') return ++leaves <= 128;
        if ((type != 'X' && type != 'Y') || in.get() != '(') return false;
        float ratio;
        if (!(in >> ratio) || !std::isfinite(ratio) || ratio <= 0 || ratio >= 1 || in.get() != ',')
            return false;
        node.sideBySide = type == 'X';
        node.ratio = ratio;
        node.first = std::make_unique<Node>();
        node.second = std::make_unique<Node>();
        return read(in, *node.first, depth + 1, leaves) && in.get() == ','
            && read(in, *node.second, depth + 1, leaves) && in.get() == ')';
    }
};

}
