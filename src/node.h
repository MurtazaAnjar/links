#ifndef NODE_H
#define NODE_H

#include "Link.h"

class Node {
private:
    Link* data;
    Node* next_node;

public:
    Node(Link* data);
    Node(Link* data, Node* parent);
    Node* next();
    void set_next(Node* child);
    Link* get_data();
};

#endif