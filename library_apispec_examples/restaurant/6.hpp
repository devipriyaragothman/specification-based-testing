#pragma once
#include <string>
#include <iostream>
#include <cassert>
#include <memory>
#include <vector>
#include "../../ast.hpp"
#include "../../algo.hpp"

// Test string 6:
// LoginOK(ownerEmail), CreateRestaurantOK(RestaurantX), AddMenuItemOK(ItemX), ViewOrdersOK, AssignOrderOK(Order1, AgentA), UpdateOrderStatusOK(Order1, Delivered)

class restaurant_example6 {
public:
    static void build(std::vector<std::unique_ptr<API>> &apis, SymbolTable &root) {
        // -------- LoginOK / Authenticate --------
        std::vector<std::unique_ptr<Expr>> pre1_args;
        pre1_args.push_back(std::make_unique<Var>("ownerEmail"));
        auto pre1 = std::make_unique<FuncCall>("in", std::move(pre1_args));

        std::vector<std::unique_ptr<Expr>> call1_args;
        call1_args.push_back(std::make_unique<Var>("ownerEmail"));
        call1_args.push_back(std::make_unique<Var>("password"));
        auto call1 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("login", std::move(call1_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post1_args;
        post1_args.push_back(std::make_unique<Var>("ownerEmail"));
        auto post1 = std::make_unique<FuncCall>("authenticated", std::move(post1_args));

        apis.push_back(std::make_unique<API>(std::move(pre1), std::move(call1),
            Response(HTTPResponseCode::OK_200, std::move(post1))));

        // -------- CreateRestaurantOK(RestaurantX) --------
        std::vector<std::unique_ptr<Expr>> token_args2;
        token_args2.push_back(std::make_unique<Var>("ownerEmail"));
        std::vector<std::unique_ptr<Expr>> pre2_args;
        pre2_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args2)));
        auto pre2 = std::make_unique<FuncCall>("and", std::move(pre2_args));

        std::vector<std::unique_ptr<Expr>> call2_args;
        call2_args.push_back(std::make_unique<Var>("RestaurantX"));
        auto call2 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("createRestaurant", std::move(call2_args)),
            Response(HTTPResponseCode::CREATED_201, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post2_args;
        post2_args.push_back(std::make_unique<Var>("RestaurantX"));
        auto post2 = std::make_unique<FuncCall>("restaurant_created", std::move(post2_args));

        apis.push_back(std::make_unique<API>(std::move(pre2), std::move(call2),
            Response(HTTPResponseCode::CREATED_201, std::move(post2))));

        // -------- AddMenuItemOK(ItemX) --------
        std::vector<std::unique_ptr<Expr>> token_args3;
        token_args3.push_back(std::make_unique<Var>("ownerEmail"));
        std::vector<std::unique_ptr<Expr>> pre3_args;
        pre3_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args3)));
        auto pre3 = std::make_unique<FuncCall>("and", std::move(pre3_args));

        std::vector<std::unique_ptr<Expr>> call3_args;
        call3_args.push_back(std::make_unique<Var>("ItemX"));
        auto call3 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("addMenuItem", std::move(call3_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post3_args;
        post3_args.push_back(std::make_unique<Var>("ItemX"));
        auto post3 = std::make_unique<FuncCall>("menu_contains", std::move(post3_args));

        apis.push_back(std::make_unique<API>(std::move(pre3), std::move(call3),
            Response(HTTPResponseCode::OK_200, std::move(post3))));

        // -------- ViewOrdersOK --------
        std::vector<std::unique_ptr<Expr>> token_args4;
        token_args4.push_back(std::make_unique<Var>("ownerEmail"));
        std::vector<std::unique_ptr<Expr>> pre4_args;
        pre4_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args4)));
        auto pre4 = std::make_unique<FuncCall>("and", std::move(pre4_args));

        auto call4 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("viewOrders", std::vector<std::unique_ptr<Expr>>{}),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        auto post4 = std::make_unique<FuncCall>("result_is_order_list", std::vector<std::unique_ptr<Expr>>{});
        apis.push_back(std::make_unique<API>(std::move(pre4), std::move(call4),
            Response(HTTPResponseCode::OK_200, std::move(post4))));

        // -------- AssignOrderOK(Order1, AgentA) --------
        std::vector<std::unique_ptr<Expr>> token_args5;
        token_args5.push_back(std::make_unique<Var>("ownerEmail"));
        std::vector<std::unique_ptr<Expr>> pre5_args;
        pre5_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args5)));
        auto pre5 = std::make_unique<FuncCall>("and", std::move(pre5_args));

        std::vector<std::unique_ptr<Expr>> call5_args;
        call5_args.push_back(std::make_unique<Var>("Order1"));
        call5_args.push_back(std::make_unique<Var>("AgentA"));
        auto call5 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("assignOrder", std::move(call5_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post5_args;
        post5_args.push_back(std::make_unique<Var>("Order1"));
        post5_args.push_back(std::make_unique<Var>("AgentA"));
        auto post5 = std::make_unique<FuncCall>("order_assigned", std::move(post5_args));

        apis.push_back(std::make_unique<API>(std::move(pre5), std::move(call5),
            Response(HTTPResponseCode::OK_200, std::move(post5))));

        // -------- UpdateOrderStatusOK(Order1, Delivered) --------
        std::vector<std::unique_ptr<Expr>> token_args6;
        token_args6.push_back(std::make_unique<Var>("ownerEmail"));
        std::vector<std::unique_ptr<Expr>> pre6_args;
        pre6_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args6)));
        auto pre6 = std::make_unique<FuncCall>("and", std::move(pre6_args));

        std::vector<std::unique_ptr<Expr>> call6_args;
        call6_args.push_back(std::make_unique<Var>("Order1"));
        call6_args.push_back(std::make_unique<Var>("Delivered"));
        auto call6 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("updateOrderStatus", std::move(call6_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post6_args;
        post6_args.push_back(std::make_unique<Var>("Order1"));
        post6_args.push_back(std::make_unique<Var>("Delivered"));
        auto post6 = std::make_unique<FuncCall>("order_status_updated", std::move(post6_args));

        apis.push_back(std::make_unique<API>(std::move(pre6), std::move(call6),
            Response(HTTPResponseCode::OK_200, std::move(post6))));

        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        sym->symtable.insert(Var("ownerEmail"));
        sym->symtable.insert(Var("password"));
        sym->symtable.insert(Var("RestaurantX"));
        sym->symtable.insert(Var("ItemX"));
        sym->symtable.insert(Var("Order1"));
        sym->symtable.insert(Var("AgentA"));
        sym->symtable.insert(Var("Delivered"));
        root.children.push_back(sym);
    }
};
