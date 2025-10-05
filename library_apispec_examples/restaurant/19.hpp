#pragma once
#include <string>
#include <iostream>
#include <cassert>
#include <memory>
#include "../../ast.hpp"
#include "../../algo.hpp"

// Test string 19:
// LoginOK(customerEmail), PlaceOrderOK(Order8), OwnerLoginOK(ownerEmail), 
// AssignOrderOK(Order8, AgentC), AgentLoginOK(agentEmail), UpdateOrderStatusOK(Order8, Delivered)

class restaurant_example19 {
public:
    static void build(std::vector<std::unique_ptr<API>> &apis, SymbolTable &root) {
        // -------- LoginOK(customerEmail) --------
        std::vector<std::unique_ptr<Expr>> pre1_args;
        pre1_args.push_back(std::make_unique<Var>("customerEmail"));
        auto pre1 = std::make_unique<FuncCall>("in", std::move(pre1_args));

        std::vector<std::unique_ptr<Expr>> call1_args;
        call1_args.push_back(std::make_unique<Var>("customerEmail"));
        call1_args.push_back(std::make_unique<Var>("password"));
        auto call1 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("login", std::move(call1_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post1_args;
        post1_args.push_back(std::make_unique<Var>("customerEmail"));
        auto post1 = std::make_unique<FuncCall>("authenticated", std::move(post1_args));

        apis.push_back(std::make_unique<API>(std::move(pre1), std::move(call1),
                     Response(HTTPResponseCode::OK_200, std::move(post1))));

        // -------- PlaceOrderOK(Order8) --------
        std::vector<std::unique_ptr<Expr>> token_args1;
        token_args1.push_back(std::make_unique<Var>("customerEmail"));
        std::vector<std::unique_ptr<Expr>> pre2_args;
        pre2_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args1)));
        auto pre2 = std::make_unique<FuncCall>("and", std::move(pre2_args));

        std::vector<std::unique_ptr<Expr>> call2_args;
        call2_args.push_back(std::make_unique<Var>("Order8"));
        auto call2 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("placeOrder", std::move(call2_args)),
            Response(HTTPResponseCode::CREATED_201, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post2_args;
        post2_args.push_back(std::make_unique<Var>("Order8"));
        post2_args.push_back(std::make_unique<Var>("customerEmail"));
        auto post2 = std::make_unique<FuncCall>("order_recorded", std::move(post2_args));

        apis.push_back(std::make_unique<API>(std::move(pre2), std::move(call2),
                     Response(HTTPResponseCode::CREATED_201, std::move(post2))));

        // -------- OwnerLoginOK(ownerEmail) --------
        std::vector<std::unique_ptr<Expr>> pre3_args;
        pre3_args.push_back(std::make_unique<Var>("ownerEmail"));
        auto pre3 = std::make_unique<FuncCall>("in", std::move(pre3_args));

        std::vector<std::unique_ptr<Expr>> call3_args;
        call3_args.push_back(std::make_unique<Var>("ownerEmail"));
        call3_args.push_back(std::make_unique<Var>("password"));
        auto call3 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("ownerLogin", std::move(call3_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post3_args;
        post3_args.push_back(std::make_unique<Var>("ownerEmail"));
        auto post3 = std::make_unique<FuncCall>("owner_authenticated", std::move(post3_args));

        apis.push_back(std::make_unique<API>(std::move(pre3), std::move(call3),
                     Response(HTTPResponseCode::OK_200, std::move(post3))));

        // -------- AssignOrderOK(Order8, AgentC) --------
        std::vector<std::unique_ptr<Expr>> token_args2;
        token_args2.push_back(std::make_unique<Var>("ownerEmail"));
        std::vector<std::unique_ptr<Expr>> pre4_args;
        pre4_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args2)));
        auto pre4 = std::make_unique<FuncCall>("and", std::move(pre4_args));

        std::vector<std::unique_ptr<Expr>> call4_args;
        call4_args.push_back(std::make_unique<Var>("Order8"));
        call4_args.push_back(std::make_unique<Var>("AgentC"));
        auto call4 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("assignOrder", std::move(call4_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post4_args;
        post4_args.push_back(std::make_unique<Var>("Order8"));
        post4_args.push_back(std::make_unique<Var>("AgentC"));
        auto post4 = std::make_unique<FuncCall>("order_assigned", std::move(post4_args));

        apis.push_back(std::make_unique<API>(std::move(pre4), std::move(call4),
                     Response(HTTPResponseCode::OK_200, std::move(post4))));

        // -------- AgentLoginOK(agentEmail) --------
        std::vector<std::unique_ptr<Expr>> pre5_args;
        pre5_args.push_back(std::make_unique<Var>("agentEmail"));
        auto pre5 = std::make_unique<FuncCall>("in", std::move(pre5_args));

        std::vector<std::unique_ptr<Expr>> call5_args;
        call5_args.push_back(std::make_unique<Var>("agentEmail"));
        call5_args.push_back(std::make_unique<Var>("password"));
        auto call5 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("login", std::move(call5_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post5_args;
        post5_args.push_back(std::make_unique<Var>("agentEmail"));
        auto post5 = std::make_unique<FuncCall>("authenticated", std::move(post5_args));

        apis.push_back(std::make_unique<API>(std::move(pre5), std::move(call5),
                     Response(HTTPResponseCode::OK_200, std::move(post5))));

        // -------- UpdateOrderStatusOK(Order8, Delivered) --------
        std::vector<std::unique_ptr<Expr>> token_args3;
        token_args3.push_back(std::make_unique<Var>("agentEmail"));
        std::vector<std::unique_ptr<Expr>> pre6_args;
        pre6_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args3)));
        auto pre6 = std::make_unique<FuncCall>("and", std::move(pre6_args));

        std::vector<std::unique_ptr<Expr>> call6_args;
        call6_args.push_back(std::make_unique<Var>("Order8"));
        call6_args.push_back(std::make_unique<Var>("Delivered"));
        auto call6 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("updateOrderStatus", std::move(call6_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post6_args;
        post6_args.push_back(std::make_unique<Var>("Order8"));
        post6_args.push_back(std::make_unique<Var>("Delivered"));
        auto post6 = std::make_unique<FuncCall>("order_status_updated", std::move(post6_args));

        apis.push_back(std::make_unique<API>(std::move(pre6), std::move(call6),
                     Response(HTTPResponseCode::OK_200, std::move(post6))));

        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        sym->symtable.insert(Var("customerEmail"));
        sym->symtable.insert(Var("agentEmail"));
        sym->symtable.insert(Var("ownerEmail"));
        sym->symtable.insert(Var("password"));
        sym->symtable.insert(Var("Order8"));
        sym->symtable.insert(Var("AgentC"));
        sym->symtable.insert(Var("Delivered"));
        root.children.push_back(sym);
    }
};
