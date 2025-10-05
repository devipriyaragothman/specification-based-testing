#pragma once
#include <string>
#include <iostream>
#include <cassert>
#include <memory>
#include "../../ast.hpp"
#include "../../algo.hpp"

// Test string 10:
// LoginOK(ownerEmail), DeleteMenuItemOK(ItemZ)

class restaurant_example10 {
public:
    static void build(std::vector<std::unique_ptr<API>> &apis, SymbolTable &root) {
        // -------- LoginOK(ownerEmail) --------
        // Precondition: ownerEmail exists in owners table (O)
        std::vector<std::unique_ptr<Expr>> pre1_args;
        pre1_args.push_back(std::make_unique<Var>("ownerEmail"));
        std::vector<std::unique_ptr<Expr>> dom_args1;
        dom_args1.push_back(std::make_unique<Var>("O"));
        pre1_args.push_back(std::make_unique<FuncCall>("dom", std::move(dom_args1)));
        auto pre1 = std::make_unique<FuncCall>("in", std::move(pre1_args));

        // API Call
        std::vector<std::unique_ptr<Expr>> call1_args;
        call1_args.push_back(std::make_unique<Var>("ownerEmail"));
        call1_args.push_back(std::make_unique<Var>("password"));
        auto call1 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("login", std::move(call1_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        // Postcondition: ownerEmail is authenticated
        std::vector<std::unique_ptr<Expr>> post1_args;
        post1_args.push_back(std::make_unique<Var>("ownerEmail"));
        auto post1 = std::make_unique<FuncCall>("authenticated", std::move(post1_args));

        apis.push_back(std::make_unique<API>(std::move(pre1), std::move(call1),
                     Response(HTTPResponseCode::OK_200, std::move(post1))));

        // -------- DeleteMenuItemOK(ItemZ) --------
        // Precondition: ItemZ exists in menu (Menu)
        std::vector<std::unique_ptr<Expr>> pre2_args;
        pre2_args.push_back(std::make_unique<Var>("ItemZ"));
        std::vector<std::unique_ptr<Expr>> dom_args2;
        dom_args2.push_back(std::make_unique<Var>("Menu"));
        pre2_args.push_back(std::make_unique<FuncCall>("dom", std::move(dom_args2)));
        auto pre2 = std::make_unique<FuncCall>("in", std::move(pre2_args));

        // API Call
        std::vector<std::unique_ptr<Expr>> call2_args;
        call2_args.push_back(std::make_unique<Var>("ItemZ"));
        auto call2 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("deleteMenuItem", std::move(call2_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        // Postcondition: ItemZ no longer in Menu
        std::vector<std::unique_ptr<Expr>> post2_args;
        post2_args.push_back(std::make_unique<Var>("ItemZ"));
        std::vector<std::unique_ptr<Expr>> dom_args3;
        dom_args3.push_back(std::make_unique<Var>("Menu"));
        post2_args.push_back(std::make_unique<FuncCall>("dom", std::move(dom_args3)));
        auto post2 = std::make_unique<FuncCall>("not_in", std::move(post2_args));

        apis.push_back(std::make_unique<API>(std::move(pre2), std::move(call2),
                     Response(HTTPResponseCode::OK_200, std::move(post2))));

        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        sym->symtable.insert(Var("ownerEmail"));
        sym->symtable.insert(Var("password"));
        sym->symtable.insert(Var("ItemZ"));
        root.children.push_back(sym);
    }
};
