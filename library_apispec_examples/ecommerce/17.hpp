#pragma once
#include <string>
#include <iostream>
#include <cassert>
#include <memory>
#include "../../ast.hpp"
#include "../../algo.hpp"

class ecommerce_example17 {
public:
    static void build(std::vector<std::unique_ptr<API>> &apis, SymbolTable &root) {
        // -------- Attempt browseProducts without login --------
        std::vector<std::unique_ptr<Expr>> token_args;
        token_args.push_back(std::make_unique<Var>("email"));
        auto pre1 = std::make_unique<FuncCall>("not_token_present", std::move(token_args));

        auto call1 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("browseProducts", std::vector<std::unique_ptr<Expr>>{}),
            Response(HTTPResponseCode::BAD_REQUEST_400, nullptr)  // No change needed in ast.hpp
        );

        auto post1 = std::make_unique<FuncCall>("unauthorized_access_blocked", std::vector<std::unique_ptr<Expr>>{});

        apis.push_back(std::make_unique<API>(
            std::move(pre1), std::move(call1),
            Response(HTTPResponseCode::BAD_REQUEST_400, std::move(post1))
        ));

        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        sym->symtable.insert(Var("email"));
        root.children.push_back(sym);
    }
};
