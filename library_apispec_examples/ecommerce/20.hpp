#pragma once
#include <string>
#include <iostream>
#include <memory>
#include "../../ast.hpp"
#include "../../algo.hpp"

class ecommerce_example20 {
public:
    static void build(std::vector<std::unique_ptr<API>> &apis, SymbolTable &root) {
        // -------- AuthLogin --------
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

        // -------- AddToCart --------
        std::vector<std::unique_ptr<Expr>> pre2_args;
        pre2_args.push_back(std::make_unique<Var>("email"));
        auto pre2 = std::make_unique<FuncCall>("token_present", std::move(pre2_args));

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
        auto cart_func = std::make_unique<FuncCall>("product_in_cart", std::move(cart_args));

        std::vector<std::unique_ptr<Expr>> eq_args;
        eq_args.push_back(std::move(cart_func));
        auto post2 = std::make_unique<FuncCall>("=", std::move(eq_args));

        apis.push_back(std::make_unique<API>(
            std::move(pre2), std::move(call2),
            Response(HTTPResponseCode::CREATED_201, std::move(post2))
        ));

        // -------- ViewCart --------
        std::vector<std::unique_ptr<Expr>> pre3_token;
        pre3_token.push_back(std::make_unique<Var>("email"));
        auto cond1 = std::make_unique<FuncCall>("token_present", std::move(pre3_token));
        auto cond2 = std::make_unique<FuncCall>("cart_not_empty", std::vector<std::unique_ptr<Expr>>{});

        std::vector<std::unique_ptr<Expr>> and_args;
        and_args.push_back(std::move(cond1));
        and_args.push_back(std::move(cond2));
        auto pre3 = std::make_unique<FuncCall>("and", std::move(and_args));

        auto call3 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("viewCart", std::vector<std::unique_ptr<Expr>>{}),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        auto post3 = std::make_unique<FuncCall>("result_is_cart_list", std::vector<std::unique_ptr<Expr>>{});

        apis.push_back(std::make_unique<API>(
            std::move(pre3), std::move(call3),
            Response(HTTPResponseCode::OK_200, std::move(post3))
        ));

        // -------- PlaceOrder --------
        std::vector<std::unique_ptr<Expr>> pre4_token;
        pre4_token.push_back(std::make_unique<Var>("email"));
        auto token_present = std::make_unique<FuncCall>("token_present", std::move(pre4_token));
        auto cart_not_empty = std::make_unique<FuncCall>("cart_not_empty", std::vector<std::unique_ptr<Expr>>{});

        std::vector<std::unique_ptr<Expr>> pre4_args;
        pre4_args.push_back(std::move(token_present));
        pre4_args.push_back(std::move(cart_not_empty));
        auto pre4 = std::make_unique<FuncCall>("and", std::move(pre4_args));

        std::vector<std::unique_ptr<Expr>> call4_args;
        call4_args.push_back(std::make_unique<Var>("address"));
        call4_args.push_back(std::make_unique<Var>("paymentMethod"));
        auto call4 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("placeOrder", std::move(call4_args)),
            Response(HTTPResponseCode::CREATED_201, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> order_args;
        order_args.push_back(std::make_unique<Var>("OrderID"));
        order_args.push_back(std::make_unique<Var>("email"));
        auto placed_func = std::make_unique<FuncCall>("order_placed", std::move(order_args));

        std::vector<std::unique_ptr<Expr>> final_eq;
        final_eq.push_back(std::move(placed_func));
        auto post4 = std::make_unique<FuncCall>("=", std::move(final_eq));

        apis.push_back(std::make_unique<API>(
            std::move(pre4), std::move(call4),
            Response(HTTPResponseCode::CREATED_201, std::move(post4))
        ));

        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        for (const char* v : {
            "email", "password", "ProductA", "quantity", "address", "paymentMethod", "OrderID"
        }) {
            sym->symtable.insert(Var(v));
        }
        root.children.push_back(sym);
    }
};
