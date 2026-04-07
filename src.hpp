#ifndef PYLIST_H
#define PYLIST_H

#include <iostream>
#include <memory>
#include <vector>
#include <unordered_set>

class pylist {
    struct Node {
        bool is_list;
        int ivalue;
        std::vector<pylist> lvalue;

        Node() : is_list(true), ivalue(0), lvalue() {}
        explicit Node(int v) : is_list(false), ivalue(v), lvalue() {}
    };

    std::shared_ptr<Node> ptr; // shared handle to implement reference semantics

    static void print_impl(std::ostream &os, const pylist &x,
                           std::unordered_set<const Node*> &in_path) {
        if (!x.ptr) {
            // treat as empty list if somehow null
            os << "[]";
            return;
        }
        if (!x.ptr->is_list) {
            os << x.ptr->ivalue;
            return;
        }
        const Node *addr = x.ptr.get();
        if (in_path.find(addr) != in_path.end()) {
            os << "[...]";
            return;
        }
        in_path.insert(addr);
        os << '[';
        for (size_t i = 0; i < x.ptr->lvalue.size(); ++i) {
            if (i) os << ", ";
            print_impl(os, x.ptr->lvalue[i], in_path);
        }
        os << ']';
        in_path.erase(addr);
    }

public:
    // default: empty list
    pylist() : ptr(std::make_shared<Node>()) {}
    // construct from int
    pylist(int v) : ptr(std::make_shared<Node>(v)) {}

    // append int
    void append(int v) {
        if (!ptr->is_list) {
            // If current node is an int, convert it into list by wrapping previous
            // But the problem never requires this; still, we ensure it won't crash
            int old = ptr->ivalue;
            ptr->is_list = true;
            ptr->lvalue.clear();
            ptr->lvalue.emplace_back(old);
        }
        ptr->lvalue.emplace_back(v);
    }

    // append pylist (by reference semantics via shared_ptr copy)
    void append(const pylist &x) {
        if (!ptr->is_list) {
            int old = ptr->ivalue;
            ptr->is_list = true;
            ptr->lvalue.clear();
            ptr->lvalue.emplace_back(old);
        }
        ptr->lvalue.push_back(x);
    }

    // pop last element, O(1)
    pylist pop() {
        if (!ptr->is_list || ptr->lvalue.empty()) {
            // Undefined in problem; return empty list to avoid UB
            return pylist();
        }
        pylist back = ptr->lvalue.back();
        ptr->lvalue.pop_back();
        return back;
    }

    // index access, returns reference to element pylist so it can be assigned
    pylist &operator[](size_t i) {
        return ptr->lvalue[i];
    }

    const pylist &operator[](size_t i) const {
        return ptr->lvalue[i];
    }

    // assign from int to this handle
    pylist &operator=(int v) {
        if (!ptr.unique()) {
            // if multiple owners, detach to keep others unchanged when assigning this handle
            ptr = std::make_shared<Node>(*ptr);
        }
        ptr->is_list = false;
        ptr->ivalue = v;
        ptr->lvalue.clear();
        return *this;
    }

    // implicit conversion to int (only valid when holding int)
    operator int() const {
        return ptr->ivalue;
    }

    friend std::ostream &operator<<(std::ostream &os, const pylist &ls) {
        std::unordered_set<const Node*> in_path;
        print_impl(os, ls, in_path);
        return os;
    }
};


#endif // PYLIST_H
