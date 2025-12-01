#include "Node.h"

// HEAD node
Node::Node(Link* data) {
    this->data = data;
    this->next_node = nullptr;
}

// Create node and attach to an existing parent
Node::Node(Link* data, Node* parent) {
    this->data = data;
    this->next_node = nullptr;
    if (parent != nullptr) {
        parent->set_next(this);
    }
}

Node* Node::next() {
    return this->next_node;
}

void Node::set_next(Node* child) {
    this->next_node = child;
}

Link* Node::get_data() {
    return this->data;
}