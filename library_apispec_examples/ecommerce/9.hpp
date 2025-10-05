#pragma once
#include <string>
#include <iostream>
#include <cassert>
#include <memory>
#include "../../ast.hpp"
#include "../../algo.hpp"

class ecommerce_example9 {
public:
    static void build(std::vector<std::unique_ptr<API>> &apis, SymbolTable &root) {
        // -------- AuthLoginFail simulated with OK_200 --------
        std::vector<std::unique_ptr<Expr>> pre1_args;
        pre1_args.push_back(std::make_unique<Var>("email"));
        auto pre1 = std::make_unique<FuncCall>("not_in", std::move(pre1_args));  // simulate invalid email

        std::vector<std::unique_ptr<Expr>> call1_args;
        call1_args.push_back(std::make_unique<Var>("email"));
        call1_args.push_back(std::make_unique<Var>("password"));
        auto call1 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("authLogin", std::move(call1_args)),
            Response(HTTPResponseCode::OK_200, nullptr)  // ✅ we use this to avoid changing ast.hpp
        );

        auto post1 = std::make_unique<FuncCall>("login_failed", std::vector<std::unique_ptr<Expr>>{});

        apis.push_back(std::make_unique<API>(
            std::move(pre1),
            std::move(call1),
            Response(HTTPResponseCode::OK_200, std::move(post1))  // ✅ same trick here
        ));

        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        sym->symtable.insert(Var("email"));
        sym->symtable.insert(Var("password"));
        root.children.push_back(sym);
    }
};
