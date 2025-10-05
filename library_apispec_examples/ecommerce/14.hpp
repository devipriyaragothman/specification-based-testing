#pragma once
#include <string>
#include <iostream>
#include <cassert>
#include <memory>
#include "../../ast.hpp"
#include "../../algo.hpp"

class ecommerce_example14 {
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


        // -------- Add ProductX --------
        std::vector<std::unique_ptr<Expr>> token_args2;
        token_args2.push_back(std::make_unique<Var>("email"));
        auto pre2 = std::make_unique<FuncCall>("and", std::move(token_args2));

        std::vector<std::unique_ptr<Expr>> call2_args;
        call2_args.push_back(std::make_unique<Var>("ProductX"));
        call2_args.push_back(std::make_unique<Var>("quantityX"));
        auto call2 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("addToCart", std::move(call2_args)),
            Response(HTTPResponseCode::CREATED_201, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> cart_args2;
        cart_args2.push_back(std::make_unique<Var>("ProductX"));
        cart_args2.push_back(std::make_unique<Var>("email"));
        std::vector<std::unique_ptr<Expr>> post2_args;
        post2_args.push_back(std::make_unique<FuncCall>("product_in_cart", std::move(cart_args2)));
        auto post2 = std::make_unique<FuncCall>("=", std::move(post2_args));

        apis.push_back(std::make_unique<API>(
            std::move(pre2), std::move(call2),
            Response(HTTPResponseCode::CREATED_201, std::move(post2))
        ));


        // -------- Remove ProductX --------
        std::vector<std::unique_ptr<Expr>> token_args3;
        token_args3.push_back(std::make_unique<Var>("email"));
        auto pre3 = std::make_unique<FuncCall>("and", std::move(token_args3));

        std::vector<std::unique_ptr<Expr>> call3_args;
        call3_args.push_back(std::make_unique<Var>("ProductX"));
        auto call3 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("removeFromCart", std::move(call3_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        auto post3 = std::make_unique<FuncCall>("cart_updated", std::vector<std::unique_ptr<Expr>>{});

        apis.push_back(std::make_unique<API>(
            std::move(pre3), std::move(call3),
            Response(HTTPResponseCode::OK_200, std::move(post3))
        ));


        // -------- Add ProductY --------
        std::vector<std::unique_ptr<Expr>> token_args4;
        token_args4.push_back(std::make_unique<Var>("email"));
        auto pre4 = std::make_unique<FuncCall>("and", std::move(token_args4));

        std::vector<std::unique_ptr<Expr>> call4_args;
        call4_args.push_back(std::make_unique<Var>("ProductY"));
        call4_args.push_back(std::make_unique<Var>("quantityY"));
        auto call4 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("addToCart", std::move(call4_args)),
            Response(HTTPResponseCode::CREATED_201, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> cart_args4;
        cart_args4.push_back(std::make_unique<Var>("ProductY"));
        cart_args4.push_back(std::make_unique<Var>("email"));
        std::vector<std::unique_ptr<Expr>> post4_args;
        post4_args.push_back(std::make_unique<FuncCall>("product_in_cart", std::move(cart_args4)));
        auto post4 = std::make_unique<FuncCall>("=", std::move(post4_args));

        apis.push_back(std::make_unique<API>(
            std::move(pre4), std::move(call4),
            Response(HTTPResponseCode::CREATED_201, std::move(post4))
        ));


        // -------- Place Order --------
        std::vector<std::unique_ptr<Expr>> token_args5;
        token_args5.push_back(std::make_unique<Var>("email"));
        std::vector<std::unique_ptr<Expr>> pre5_args;
        pre5_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args5)));
        pre5_args.push_back(std::make_unique<FuncCall>("cart_not_empty", std::vector<std::unique_ptr<Expr>>{}));
        auto pre5 = std::make_unique<FuncCall>("and", std::move(pre5_args));

        std::vector<std::unique_ptr<Expr>> call5_args;
        call5_args.push_back(std::make_unique<Var>("address"));
        call5_args.push_back(std::make_unique<Var>("paymentMethod"));
        auto call5 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("placeOrder", std::move(call5_args)),
            Response(HTTPResponseCode::CREATED_201, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> order_args5;
        order_args5.push_back(std::make_unique<Var>("OrderID"));
        order_args5.push_back(std::make_unique<Var>("email"));
        std::vector<std::unique_ptr<Expr>> post5_args;
        post5_args.push_back(std::make_unique<FuncCall>("order_placed", std::move(order_args5)));
        auto post5 = std::make_unique<FuncCall>("=", std::move(post5_args));

        apis.push_back(std::make_unique<API>(
            std::move(pre5), std::move(call5),
            Response(HTTPResponseCode::CREATED_201, std::move(post5))
        ));


        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        sym->symtable.insert(Var("email"));
        sym->symtable.insert(Var("password"));
        sym->symtable.insert(Var("ProductX"));
        sym->symtable.insert(Var("quantityX"));
        sym->symtable.insert(Var("ProductY"));
        sym->symtable.insert(Var("quantityY"));
        sym->symtable.insert(Var("address"));
        sym->symtable.insert(Var("paymentMethod"));
        sym->symtable.insert(Var("OrderID"));
        root.children.push_back(sym);
    }
};
