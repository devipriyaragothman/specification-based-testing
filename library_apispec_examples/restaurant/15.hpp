#pragma once
#include <string>
#include <iostream>
#include <cassert>
#include <memory>
#include "../../ast.hpp"
#include "../../algo.hpp"

// Test string 15:
// LoginOK(agentEmail), ViewAssignedOrdersOK

class restaurant_example15 {
public:
    static void build(std::vector<std::unique_ptr<API>> &apis, SymbolTable &root) {
        // -------- LoginOK / Authenticate --------
        std::vector<std::unique_ptr<Expr>> pre1_args;
        pre1_args.push_back(std::make_unique<Var>("agentEmail"));
        auto pre1 = std::make_unique<FuncCall>("in", std::move(pre1_args));

        std::vector<std::unique_ptr<Expr>> call1_args;
        call1_args.push_back(std::make_unique<Var>("agentEmail"));
        call1_args.push_back(std::make_unique<Var>("password"));
        auto call1 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("login", std::move(call1_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post1_args;
        post1_args.push_back(std::make_unique<Var>("agentEmail"));
        auto post1 = std::make_unique<FuncCall>("authenticated", std::move(post1_args));

        apis.push_back(std::make_unique<API>(std::move(pre1), std::move(call1),
                     Response(HTTPResponseCode::OK_200, std::move(post1))));

        // -------- ViewAssignedOrdersOK --------
        std::vector<std::unique_ptr<Expr>> token_args1;
        token_args1.push_back(std::make_unique<Var>("agentEmail"));
        std::vector<std::unique_ptr<Expr>> pre2_args;
        pre2_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args1)));
        auto pre2 = std::make_unique<FuncCall>("and", std::move(pre2_args));

        auto call2 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("viewAssignedOrders", std::vector<std::unique_ptr<Expr>>{}),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        auto post2 = std::make_unique<FuncCall>("result_is_assigned_order_list", std::vector<std::unique_ptr<Expr>>{});
        apis.push_back(std::make_unique<API>(std::move(pre2), std::move(call2),
                     Response(HTTPResponseCode::OK_200, std::move(post2))));

        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        sym->symtable.insert(Var("agentEmail"));
        sym->symtable.insert(Var("password"));
        root.children.push_back(sym);
    }
};
