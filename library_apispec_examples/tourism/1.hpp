#pragma once
#include <string>
#include <iostream>
#include <cassert>
#include <memory>
#include "ast.hpp"
#include "algo.hpp"

class tourism_example1 {
public:
    static void build(std::vector<std::unique_ptr<API>> &apis, SymbolTable &root) {
        // -------- LoginOK --------
        std::vector<std::unique_ptr<Expr>> pre1_args;
        pre1_args.push_back(std::make_unique<Var>("email"));
        auto pre1 = std::make_unique<FuncCall>("in", std::move(pre1_args));

        std::vector<std::unique_ptr<Expr>> call1_args;
        call1_args.push_back(std::make_unique<Var>("email"));
        call1_args.push_back(std::make_unique<Var>("password"));
        auto call1 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("login", std::move(call1_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post1_args;
        post1_args.push_back(std::make_unique<Var>("email"));
        auto post1 = std::make_unique<FuncCall>("authenticated", std::move(post1_args));

        apis.push_back(std::make_unique<API>(std::move(pre1), std::move(call1),
                     Response(HTTPResponseCode::OK_200, std::move(post1))));

        // -------- BrowseToursOK --------
        std::vector<std::unique_ptr<Expr>> pre2_args;
        std::vector<std::unique_ptr<Expr>> token_check;
        token_check.push_back(std::make_unique<Var>("email"));
        pre2_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_check)));
        auto pre2 = std::make_unique<FuncCall>("and", std::move(pre2_args));

        auto call2 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("browseTours", std::vector<std::unique_ptr<Expr>>{}),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        auto post2 = std::make_unique<FuncCall>("result_is_tour_list", std::vector<std::unique_ptr<Expr>>{});

        apis.push_back(std::make_unique<API>(std::move(pre2), std::move(call2),
                     Response(HTTPResponseCode::OK_200, std::move(post2))));

        // -------- SelectTourOK(Tour3) --------
        std::vector<std::unique_ptr<Expr>> pre3_args;
        std::vector<std::unique_ptr<Expr>> token_check2;
        token_check2.push_back(std::make_unique<Var>("email"));
        pre3_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_check2)));
        auto pre3 = std::make_unique<FuncCall>("and", std::move(pre3_args));

        std::vector<std::unique_ptr<Expr>> call3_args;
        call3_args.push_back(std::make_unique<Var>("Tour3"));
        auto call3 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("selectTour", std::move(call3_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post3_args;
        std::vector<std::unique_ptr<Expr>> tour_selected_args;
        tour_selected_args.push_back(std::make_unique<Var>("Tour3"));
        post3_args.push_back(std::make_unique<FuncCall>("tour_selected", std::move(tour_selected_args)));
        auto post3 = std::make_unique<FuncCall>("=", std::move(post3_args));

        apis.push_back(std::make_unique<API>(std::move(pre3), std::move(call3),
                     Response(HTTPResponseCode::OK_200, std::move(post3))));

        // -------- AddToCartOK(Tour3) --------
        std::vector<std::unique_ptr<Expr>> pre4_args;
        std::vector<std::unique_ptr<Expr>> token_check3;
        token_check3.push_back(std::make_unique<Var>("email"));
        pre4_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_check3)));
        auto pre4 = std::make_unique<FuncCall>("and", std::move(pre4_args));

        std::vector<std::unique_ptr<Expr>> call4_args;
        call4_args.push_back(std::make_unique<Var>("Tour3"));
        auto call4 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("addToCart", std::move(call4_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post4_args;
        std::vector<std::unique_ptr<Expr>> tour_in_cart_args;
        tour_in_cart_args.push_back(std::make_unique<Var>("Tour3"));
        post4_args.push_back(std::make_unique<FuncCall>("tour_in_cart", std::move(tour_in_cart_args)));
        auto post4 = std::make_unique<FuncCall>("=", std::move(post4_args));

        apis.push_back(std::make_unique<API>(std::move(pre4), std::move(call4),
                     Response(HTTPResponseCode::OK_200, std::move(post4))));

        // -------- PlaceOrderOK(Order2001) --------
        std::vector<std::unique_ptr<Expr>> pre5_args;
        std::vector<std::unique_ptr<Expr>> token_check4;
        token_check4.push_back(std::make_unique<Var>("email"));
        pre5_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_check4)));
        pre5_args.push_back(std::make_unique<FuncCall>("cart_not_empty", std::vector<std::unique_ptr<Expr>>{}));
        auto pre5 = std::make_unique<FuncCall>("and", std::move(pre5_args));

        std::vector<std::unique_ptr<Expr>> call5_args;
        call5_args.push_back(std::make_unique<Var>("Order2001"));
        auto call5 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("placeOrder", std::move(call5_args)),
            Response(HTTPResponseCode::CREATED_201, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post5_args;
        std::vector<std::unique_ptr<Expr>> order_placed_args;
        order_placed_args.push_back(std::make_unique<Var>("Order2001"));
        post5_args.push_back(std::make_unique<FuncCall>("order_placed", std::move(order_placed_args)));
        auto post5 = std::make_unique<FuncCall>("=", std::move(post5_args));

        apis.push_back(std::make_unique<API>(std::move(pre5), std::move(call5),
                     Response(HTTPResponseCode::CREATED_201, std::move(post5))));

        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        sym->symtable.insert(Var("email"));
        sym->symtable.insert(Var("password"));
        sym->symtable.insert(Var("Tour3"));
        sym->symtable.insert(Var("Order2001"));
        root.children.push_back(sym);
    }
};