#include <iostream>
#include <vector>
#include <memory>

// Include your AST and build-related headers
#include "library_apispec_examples/Plumbify_tests/25.hpp"
#include "ast.hpp"              // AST node definitions (Expr, API, etc.)
#include "algo.hpp"             // SymbolTable, helper functions, etc.
#include "PrintVisitor.hpp"     // Your visitor class to print AST

using namespace std;

int main() {
    // Step 1: Create the vector to hold APIs and the symbol tabless
    vector<unique_ptr<API>> apis;
    SymbolTable root;

    // Step 2: Use your custom DSL to build the AST for restaurant flow
     plumbify_example25::build(apis, root);

    // Step 3: Create an instance of the PrintVisitor
    PrintVisitor visitor;

    // Step 4: Traverse and print the ASTs of each API
    for (const auto& api : apis) {
        cout << "\n=== API Tree ===\n";
        api->accept(visitor);  // Visitor pattern to print
    }

    return 0;
}


