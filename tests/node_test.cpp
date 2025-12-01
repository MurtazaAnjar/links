#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/benchmark/catch_constructor.hpp>
#include <catch2/generators/catch_generators_range.hpp>

#include "../src/node.h"
#include "../src/link.h"

TEST_CASE("Node stores the correct Link object") {
    Link gold("Gold");
    Node node(&gold);

    REQUIRE(node.get_data()->get_material() == "Gold");
}

TEST_CASE("Node next() returns nullptr when no child is set") {
    Link gold("Gold");
    Node node(&gold);

    REQUIRE(node.next() == nullptr);
}

TEST_CASE("Node can link to another node via set_next") {
    Link gold("Gold");
    Link silver("Silver");

    Node node_one(&gold);
    Node node_two(&silver);

    node_one.set_next(&node_two);

    REQUIRE(node_one.next() == &node_two);
    REQUIRE(node_one.next()->get_data()->get_material() == "Silver");
}

TEST_CASE("Parent constructor attaches child automatically") {
    Link gold("Gold");
    Link silver("Silver");

    Node node_one(&gold);
    Node node_two(&silver, &node_one);

    REQUIRE(node_one.next() == &node_two);
    REQUIRE(node_two.next() == nullptr);
}

TEST_CASE("Chained node traversal works correctly") {
    Link gold("Gold");
    Link silver("Silver");
    Link bronze("Bronze");

    Node node_one(&gold);
    Node node_two(&silver, &node_one);
    Node node_three(&bronze, &node_two);

    REQUIRE(node_one.next() == &node_two);
    REQUIRE(node_one.next()->next() == &node_three);
    REQUIRE(node_one.next()->next()->get_data()->get_material() == "Bronze");
}

TEST_CASE("Multiple consecutive attachments maintain correct ordering") {
    Link a("A");
    Link b("B");
    Link c("C");

    Node node_a(&a);
    Node node_b(&b, &node_a);
    Node node_c(&c, &node_b);

    REQUIRE(node_a.next() == &node_b);
    REQUIRE(node_a.next()->next() == &node_c);
    REQUIRE(node_c.next() == nullptr);
}