#pragma once
#include <string>
#include <iostream>
#include <cassert>
#include <memory>
#include "../../ast.hpp"
#include "../../algo.hpp"

// Test string 16:
// RegisterUserOK(email), LoginOK(email), BrowseRestaurantsOK, ViewMenuOK(RestaurantX), 
// AddToCartOK(ItemX), PlaceOrderOK(Order5), ViewOrdersOK, OwnerLoginOK(ownerEmail), 
// ViewOrdersOK, AssignOrderOK(Order5, AgentA)

class restaurant_example16 {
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

        // -------- LoginOK(email) --------
        std::vector<std::unique_ptr<Expr>> pre2_args;
        pre2_args.push_back(std::make_unique<Var>("email"));
        auto pre2 = std::make_unique<FuncCall>("in", std::move(pre2_args));

        std::vector<std::unique_ptr<Expr>> call2_args;
        call2_args.push_back(std::make_unique<Var>("email"));
        call2_args.push_back(std::make_unique<Var>("password"));
        auto call2 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("login", std::move(call2_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post2_args;
        post2_args.push_back(std::make_unique<Var>("email"));
        auto post2 = std::make_unique<FuncCall>("authenticated", std::move(post2_args));

        apis.push_back(std::make_unique<API>(std::move(pre2), std::move(call2),
                     Response(HTTPResponseCode::OK_200, std::move(post2))));

        // -------- BrowseRestaurantsOK --------
        std::vector<std::unique_ptr<Expr>> token_args1;
        token_args1.push_back(std::make_unique<Var>("email"));
        std::vector<std::unique_ptr<Expr>> pre3_args;
        pre3_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args1)));
        auto pre3 = std::make_unique<FuncCall>("and", std::move(pre3_args));

        auto call3 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("browseRestaurants", std::vector<std::unique_ptr<Expr>>{}),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        auto post3 = std::make_unique<FuncCall>("result_is_restaurant_list", std::vector<std::unique_ptr<Expr>>{});
        apis.push_back(std::make_unique<API>(std::move(pre3), std::move(call3),
                     Response(HTTPResponseCode::OK_200, std::move(post3))));

        // -------- ViewMenuOK(RestaurantX) --------
        std::vector<std::unique_ptr<Expr>> token_args2;
        token_args2.push_back(std::make_unique<Var>("email"));
        std::vector<std::unique_ptr<Expr>> pre4_args;
        pre4_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args2)));
        auto pre4 = std::make_unique<FuncCall>("and", std::move(pre4_args));

        std::vector<std::unique_ptr<Expr>> call4_args;
        call4_args.push_back(std::make_unique<Var>("RestaurantX"));
        auto call4 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("viewMenu", std::move(call4_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        auto post4 = std::make_unique<FuncCall>("result_is_menu", std::vector<std::unique_ptr<Expr>>{});
        apis.push_back(std::make_unique<API>(std::move(pre4), std::move(call4),
                     Response(HTTPResponseCode::OK_200, std::move(post4))));

        // -------- AddToCartOK(ItemX) --------
        std::vector<std::unique_ptr<Expr>> token_args3;
        token_args3.push_back(std::make_unique<Var>("email"));
        std::vector<std::unique_ptr<Expr>> pre5_args;
        pre5_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args3)));
        auto pre5 = std::make_unique<FuncCall>("and", std::move(pre5_args));

        std::vector<std::unique_ptr<Expr>> call5_args;
        call5_args.push_back(std::make_unique<Var>("ItemX"));
        auto call5 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("addToCart", std::move(call5_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post5_args;
        post5_args.push_back(std::make_unique<Var>("email"));
        post5_args.push_back(std::make_unique<Var>("ItemX"));
        auto post5 = std::make_unique<FuncCall>("cart_contains", std::move(post5_args));

        apis.push_back(std::make_unique<API>(std::move(pre5), std::move(call5),
                     Response(HTTPResponseCode::OK_200, std::move(post5))));

        // -------- PlaceOrderOK(Order5) --------
        std::vector<std::unique_ptr<Expr>> token_args4;
        token_args4.push_back(std::make_unique<Var>("email"));
        std::vector<std::unique_ptr<Expr>> pre6_args;
        pre6_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args4)));
        auto pre6 = std::make_unique<FuncCall>("and", std::move(pre6_args));

        std::vector<std::unique_ptr<Expr>> call6_args;
        call6_args.push_back(std::make_unique<Var>("Order5"));
        auto call6 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("placeOrder", std::move(call6_args)),
            Response(HTTPResponseCode::CREATED_201, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post6_args;
        post6_args.push_back(std::make_unique<Var>("Order5"));
        post6_args.push_back(std::make_unique<Var>("email"));
        auto post6 = std::make_unique<FuncCall>("order_recorded", std::move(post6_args));

        apis.push_back(std::make_unique<API>(std::move(pre6), std::move(call6),
                     Response(HTTPResponseCode::CREATED_201, std::move(post6))));

        // -------- ViewOrdersOK (customer) --------
        std::vector<std::unique_ptr<Expr>> token_args5;
        token_args5.push_back(std::make_unique<Var>("email"));
        std::vector<std::unique_ptr<Expr>> pre7_args;
        pre7_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args5)));
        auto pre7 = std::make_unique<FuncCall>("and", std::move(pre7_args));

        auto call7 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("viewOrders", std::vector<std::unique_ptr<Expr>>{}),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        auto post7 = std::make_unique<FuncCall>("result_is_order_list", std::vector<std::unique_ptr<Expr>>{});
        apis.push_back(std::make_unique<API>(std::move(pre7), std::move(call7),
                     Response(HTTPResponseCode::OK_200, std::move(post7))));

        // -------- OwnerLoginOK(ownerEmail) --------
        std::vector<std::unique_ptr<Expr>> pre8_args;
        pre8_args.push_back(std::make_unique<Var>("ownerEmail"));
        auto pre8 = std::make_unique<FuncCall>("in", std::move(pre8_args));

        std::vector<std::unique_ptr<Expr>> call8_args;
        call8_args.push_back(std::make_unique<Var>("ownerEmail"));
        call8_args.push_back(std::make_unique<Var>("password"));
        auto call8 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("ownerLogin", std::move(call8_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post8_args;
        post8_args.push_back(std::make_unique<Var>("ownerEmail"));
        auto post8 = std::make_unique<FuncCall>("owner_authenticated", std::move(post8_args));

        apis.push_back(std::make_unique<API>(std::move(pre8), std::move(call8),
                     Response(HTTPResponseCode::OK_200, std::move(post8))));

        // -------- ViewOrdersOK (owner) --------
        std::vector<std::unique_ptr<Expr>> token_args6;
        token_args6.push_back(std::make_unique<Var>("ownerEmail"));
        std::vector<std::unique_ptr<Expr>> pre9_args;
        pre9_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args6)));
        auto pre9 = std::make_unique<FuncCall>("and", std::move(pre9_args));

        auto call9 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("viewOrders", std::vector<std::unique_ptr<Expr>>{}),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        auto post9 = std::make_unique<FuncCall>("result_is_order_list", std::vector<std::unique_ptr<Expr>>{});
        apis.push_back(std::make_unique<API>(std::move(pre9), std::move(call9),
                     Response(HTTPResponseCode::OK_200, std::move(post9))));

        // -------- AssignOrderOK(Order5, AgentA) --------
        std::vector<std::unique_ptr<Expr>> token_args7;
        token_args7.push_back(std::make_unique<Var>("ownerEmail"));
        std::vector<std::unique_ptr<Expr>> pre10_args;
        pre10_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args7)));
        auto pre10 = std::make_unique<FuncCall>("and", std::move(pre10_args));

        std::vector<std::unique_ptr<Expr>> call10_args;
        call10_args.push_back(std::make_unique<Var>("Order5"));
        call10_args.push_back(std::make_unique<Var>("AgentA"));
        auto call10 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("assignOrder", std::move(call10_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post10_args;
        post10_args.push_back(std::make_unique<Var>("Order5"));
        post10_args.push_back(std::make_unique<Var>("AgentA"));
        auto post10 = std::make_unique<FuncCall>("order_assigned", std::move(post10_args));

        apis.push_back(std::make_unique<API>(std::move(pre10), std::move(call10),
                     Response(HTTPResponseCode::OK_200, std::move(post10))));

        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        sym->symtable.insert(Var("email"));
        sym->symtable.insert(Var("password"));
        sym->symtable.insert(Var("firstName"));
        sym->symtable.insert(Var("lastName"));
        sym->symtable.insert(Var("RestaurantX"));
        sym->symtable.insert(Var("ItemX"));
        sym->symtable.insert(Var("Order5"));
        sym->symtable.insert(Var("ownerEmail"));
        sym->symtable.insert(Var("AgentA"));
        root.children.push_back(sym);
    }
};
