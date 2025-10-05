#pragma once
#include <string>
#include <iostream>
#include <cassert>
#include <memory>
#include "../ast.hpp"
#include "../algo.hpp"

class tourism_example2 {
public:
    static void build(std::vector<std::unique_ptr<API>> &apis, SymbolTable &root) {
        // -------- RegisterUserOK --------
        std::vector<std::unique_ptr<Expr>> pre1_args;
        pre1_args.push_back(std::make_unique<Var>("email"));
        std::vector<std::unique_ptr<Expr>> dom_args1;
        dom_args1.push_back(std::make_unique<Var>("U"));
        pre1_args.push_back(std::make_unique<FuncCall>("dom", std::move(dom_args1)));
        auto pre1 = std::make_unique<FuncCall>("not_in", std::move(pre1_args));

        std::vector<std::unique_ptr<Expr>> call1_args;
        call1_args.push_back(std::make_unique<Var>("email"));
        call1_args.push_back(std::make_unique<Var>("password"));
        call1_args.push_back(std::make_unique<Var>("firstName"));
        call1_args.push_back(std::make_unique<Var>("lastName"));
        auto call1 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("registerUser", std::move(call1_args)),
            Response(HTTPResponseCode::CREATED_201, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post1_args1;
        post1_args1.push_back(std::make_unique<Var>("U"));
        auto u_prime = std::make_unique<FuncCall>("'", std::move(post1_args1));
        std::vector<std::unique_ptr<Expr>> index1;
        index1.push_back(std::move(u_prime));
        index1.push_back(std::make_unique<Var>("email"));

        std::vector<std::unique_ptr<Expr>> post1_args;
        post1_args.push_back(std::make_unique<FuncCall>("[]", std::move(index1)));
        post1_args.push_back(std::make_unique<Var>("password"));
        auto post1 = std::make_unique<FuncCall>("=", std::move(post1_args));

        apis.push_back(std::make_unique<API>(std::move(pre1), std::move(call1),
                     Response(HTTPResponseCode::CREATED_201, std::move(post1))));

        // -------- AuthenticateOK --------
        std::vector<std::unique_ptr<Expr>> pre2_args;
        pre2_args.push_back(std::make_unique<Var>("email"));
        auto pre2 = std::make_unique<FuncCall>("in", std::move(pre2_args));

        std::vector<std::unique_ptr<Expr>> call2_args;
        call2_args.push_back(std::make_unique<Var>("email"));
        call2_args.push_back(std::make_unique<Var>("password"));
        auto call2 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("authenticate", std::move(call2_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post2_args;
        post2_args.push_back(std::make_unique<Var>("email"));
        auto post2 = std::make_unique<FuncCall>("authenticated", std::move(post2_args));

        apis.push_back(std::make_unique<API>(std::move(pre2), std::move(call2),
                     Response(HTTPResponseCode::OK_200, std::move(post2))));

        // -------- BrowseToursOK --------
        std::vector<std::unique_ptr<Expr>> pre3_args;
        std::vector<std::unique_ptr<Expr>> token_check;
        token_check.push_back(std::make_unique<Var>("email"));
        pre3_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_check)));
        auto pre3 = std::make_unique<FuncCall>("and", std::move(pre3_args));

        auto call3 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("browseTours", std::vector<std::unique_ptr<Expr>>{}),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        auto post3 = std::make_unique<FuncCall>("result_is_tour_list", std::vector<std::unique_ptr<Expr>>{});

        apis.push_back(std::make_unique<API>(std::move(pre3), std::move(call3),
                     Response(HTTPResponseCode::OK_200, std::move(post3))));

        // -------- SelectTourOK(Tour7) --------
        std::vector<std::unique_ptr<Expr>> pre4_args;
        std::vector<std::unique_ptr<Expr>> token_check2;
        token_check2.push_back(std::make_unique<Var>("email"));
        pre4_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_check2)));
        auto pre4 = std::make_unique<FuncCall>("and", std::move(pre4_args));

        std::vector<std::unique_ptr<Expr>> call4_args;
        call4_args.push_back(std::make_unique<Var>("Tour7"));
        auto call4 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("selectTour", std::move(call4_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post4_args;
        post4_args.push_back(std::make_unique<FuncCall>("tour_selected", std::move(call4_args)));
        auto post4 = std::make_unique<FuncCall>("=", std::move(post4_args));

        apis.push_back(std::make_unique<API>(std::move(pre4), std::move(call4),
                     Response(HTTPResponseCode::OK_200, std::move(post4))));

        // -------- AddToCartOK(Tour7) --------
        std::vector<std::unique_ptr<Expr>> pre5_args;
        std::vector<std::unique_ptr<Expr>> token_check3;
        token_check3.push_back(std::make_unique<Var>("email"));
        pre5_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_check3)));
        auto pre5 = std::make_unique<FuncCall>("and", std::move(pre5_args));

        std::vector<std::unique_ptr<Expr>> call5_args;
        call5_args.push_back(std::make_unique<Var>("Tour7"));
        auto call5 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("addToCart", std::move(call5_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post5_args;
        post5_args.push_back(std::make_unique<FuncCall>("tour_in_cart", std::move(call5_args)));
        auto post5 = std::make_unique<FuncCall>("=", std::move(post5_args));

        apis.push_back(std::make_unique<API>(std::move(pre5), std::move(call5),
                     Response(HTTPResponseCode::OK_200, std::move(post5))));

        // -------- PlaceOrderOK(Order1001) --------
        std::vector<std::unique_ptr<Expr>> pre6_args;
        std::vector<std::unique_ptr<Expr>> token_check4;
        token_check4.push_back(std::make_unique<Var>("email"));
        pre6_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_check4)));
        pre6_args.push_back(std::make_unique<FuncCall>("cart_not_empty", std::vector<std::unique_ptr<Expr>>{}));
        auto pre6 = std::make_unique<FuncCall>("and", std::move(pre6_args));

        std::vector<std::unique_ptr<Expr>> call6_args;
        call6_args.push_back(std::make_unique<Var>("Order1001"));
        auto call6 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("placeOrder", std::move(call6_args)),
            Response(HTTPResponseCode::CREATED_201, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post6_args;
        post6_args.push_back(std::make_unique<FuncCall>("order_placed", std::move(call6_args)));
        auto post6 = std::make_unique<FuncCall>("=", std::move(post6_args));

        apis.push_back(std::make_unique<API>(std::move(pre6), std::move(call6),
                     Response(HTTPResponseCode::CREATED_201, std::move(post6))));

        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        sym->symtable.insert(Var("email"));
        sym->symtable.insert(Var("password"));
        sym->symtable.insert(Var("firstName"));
        sym->symtable.insert(Var("lastName"));
        sym->symtable.insert(Var("Tour7"));
        sym->symtable.insert(Var("Order1001"));
        root.children.push_back(sym);
    }
};
