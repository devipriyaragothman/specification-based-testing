#pragma once
#include <string>
#include <iostream>
#include <cassert>
#include <memory>
#include "../../ast.hpp"
#include "../../algo.hpp"

class ecommerce_example15 {
public:
    static void build(std::vector<std::unique_ptr<API>> &apis, SymbolTable &root) {
        // -------- AuthLoginOK --------
        std::vector<std::unique_ptr<Expr>> pre1_args;
        pre1_args.push_back(std::make_unique<Var>("email"));
        auto pre1 = std::make_unique<FuncCall>("in", std::move(pre1_args));

        std::vector<std::unique_ptr<Expr>> call1_args;
        call1_args.push_back(std::make_unique<Var>("email"));
        call1_args.push_back(std::make_unique<Var>("password"));
        auto call1 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("authLogin", std::move(call1_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post1_args;
        post1_args.push_back(std::make_unique<Var>("email"));
        auto post1 = std::make_unique<FuncCall>("authenticated", std::move(post1_args));

        apis.push_back(std::make_unique<API>(
            std::move(pre1), std::move(call1),
            Response(HTTPResponseCode::OK_200, std::move(post1))
        ));


        // -------- PlaceOrder with empty cart (invalid) --------
        std::vector<std::unique_ptr<Expr>> token_args;
        token_args.push_back(std::make_unique<Var>("email"));

        std::vector<std::unique_ptr<Expr>> pre2_args;
        pre2_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args)));
        pre2_args.push_back(std::make_unique<FuncCall>("cart_is_empty", std::vector<std::unique_ptr<Expr>>{}));
        auto pre2 = std::make_unique<FuncCall>("and", std::move(pre2_args));

        std::vector<std::unique_ptr<Expr>> call2_args;
        call2_args.push_back(std::make_unique<Var>("address"));
        call2_args.push_back(std::make_unique<Var>("paymentMethod"));
        auto call2 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("placeOrder", std::move(call2_args)),
            Response(HTTPResponseCode::BAD_REQUEST_400, nullptr)  // ❌ Expected to fail
        );

        auto post2 = std::make_unique<FuncCall>("order_failed_empty_cart", std::vector<std::unique_ptr<Expr>>{});

        apis.push_back(std::make_unique<API>(
            std::move(pre2), std::move(call2),
            Response(HTTPResponseCode::BAD_REQUEST_400, std::move(post2))
        ));


        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        sym->symtable.insert(Var("email"));
        sym->symtable.insert(Var("password"));
        sym->symtable.insert(Var("address"));
        sym->symtable.insert(Var("paymentMethod"));
        root.children.push_back(sym);
    }
};
