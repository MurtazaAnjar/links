#include <iostream>
#include "src/link.h"
#include "src/node.h"
using namespace std;

int main() {

  Link gold("Gold");
  Node node_one(&gold);

  Link silver("Silver");
  Node node_two(&silver, &node_one);

  Link bronze("Bronze");
  Node node_three(&bronze, &node_two);

  // Retrieve nodes
  Node* retrieved_node_two = node_one.next();
  Node* retrieved_node_three = node_two.next();

  // Print verification
  cout << "Node two contains: "
       << retrieved_node_two->get_data()->get_material() << endl;

  cout << "Node three contains: "
       << retrieved_node_three->get_data()->get_material() << endl;

  return 0;
}