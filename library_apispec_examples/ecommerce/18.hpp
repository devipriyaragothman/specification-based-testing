#pragma once
#include <string>
#include <iostream>
#include <memory>
#include "../../ast.hpp"
#include "../../algo.hpp"

class ecommerce_example18 {
public:
    static void build(std::vector<std::unique_ptr<API>> &apis, SymbolTable &root) {
        // -------- Login --------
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

        // -------- Add to Cart --------
        std::vector<std::unique_ptr<Expr>> pre2_args;
        pre2_args.push_back(std::make_unique<Var>("email"));
        auto pre2 = std::make_unique<FuncCall>("and", std::move(pre2_args));

        std::vector<std::unique_ptr<Expr>> call2_args;
        call2_args.push_back(std::make_unique<Var>("ProductA"));
        call2_args.push_back(std::make_unique<Var>("quantity"));
        auto call2 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("addToCart", std::move(call2_args)),
            Response(HTTPResponseCode::CREATED_201, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> cart_args;
        cart_args.push_back(std::make_unique<Var>("ProductA"));
        cart_args.push_back(std::make_unique<Var>("email"));
        auto post_cart = std::make_unique<FuncCall>("product_in_cart", std::move(cart_args));

        std::vector<std::unique_ptr<Expr>> post2_args;
        post2_args.push_back(std::move(post_cart));
        auto post2 = std::make_unique<FuncCall>("=", std::move(post2_args));

        apis.push_back(std::make_unique<API>(
            std::move(pre2), std::move(call2),
            Response(HTTPResponseCode::CREATED_201, std::move(post2))
        ));

        // -------- Place Order --------
        std::vector<std::unique_ptr<Expr>> pre3_args;

        std::vector<std::unique_ptr<Expr>> token_inner;
        token_inner.push_back(std::make_unique<Var>("email"));
        auto token_present = std::make_unique<FuncCall>("token_present", std::move(token_inner));

        std::vector<std::unique_ptr<Expr>> cart_check; // empty args
        auto cart_not_empty = std::make_unique<FuncCall>("cart_not_empty", std::move(cart_check));

        pre3_args.push_back(std::move(token_present));
        pre3_args.push_back(std::move(cart_not_empty));
        auto pre3 = std::make_unique<FuncCall>("and", std::move(pre3_args));

        std::vector<std::unique_ptr<Expr>> call3_args;
        call3_args.push_back(std::make_unique<Var>("address"));
        call3_args.push_back(std::make_unique<Var>("paymentMethod"));
        auto call3 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("placeOrder", std::move(call3_args)),
            Response(HTTPResponseCode::CREATED_201, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> order_args;
        order_args.push_back(std::make_unique<Var>("OrderID"));
        order_args.push_back(std::make_unique<Var>("email"));
        auto order_placed = std::make_unique<FuncCall>("order_placed", std::move(order_args));

        std::vector<std::unique_ptr<Expr>> post3_args;
        post3_args.push_back(std::move(order_placed));
        auto post3 = std::make_unique<FuncCall>("=", std::move(post3_args));

        apis.push_back(std::make_unique<API>(
            std::move(pre3), std::move(call3),
            Response(HTTPResponseCode::CREATED_201, std::move(post3))
        ));

        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        for (const char* var : {
            "email", "password", "ProductA", "quantity", "address", "paymentMethod", "OrderID"
        }) {
            sym->symtable.insert(Var(var));
        }
        root.children.push_back(sym);
    }
};
