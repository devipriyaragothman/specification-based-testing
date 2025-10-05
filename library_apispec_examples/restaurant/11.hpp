#pragma once
#include <string>
#include <iostream>
#include <cassert>
#include <memory>
#include "../../ast.hpp"
#include "../../algo.hpp"

// Test string 11:
// LoginOK(agentEmail), UpdateAvailabilityOK(Available),
// ViewAssignedOrdersOK, UpdateOrderStatusOK(Order1, PickedUp),
// UpdateOrderStatusOK(Order1, Delivered)

class restaurant_example11 {
public:
    static void build(std::vector<std::unique_ptr<API>> &apis, SymbolTable &root) {
        // -------- LoginOK(agentEmail) --------
        {
            std::vector<std::unique_ptr<Expr>> pre_args;
            pre_args.push_back(std::make_unique<Var>("agentEmail"));
            auto pre = std::make_unique<FuncCall>("in", std::move(pre_args));

            std::vector<std::unique_ptr<Expr>> call_args;
            call_args.push_back(std::make_unique<Var>("agentEmail"));
            call_args.push_back(std::make_unique<Var>("password"));
            auto call = std::make_unique<APIcall>(
                std::make_unique<FuncCall>("login", std::move(call_args)),
                Response(HTTPResponseCode::OK_200, nullptr)
            );

            std::vector<std::unique_ptr<Expr>> post_args;
            post_args.push_back(std::make_unique<Var>("agentEmail"));
            auto post = std::make_unique<FuncCall>("authenticated", std::move(post_args));

            apis.push_back(std::make_unique<API>(std::move(pre), std::move(call),
                         Response(HTTPResponseCode::OK_200, std::move(post))));
        }

        // -------- UpdateAvailabilityOK(Available) --------
        {
            std::vector<std::unique_ptr<Expr>> token_args;
            token_args.push_back(std::make_unique<Var>("agentEmail"));
            auto pre = std::make_unique<FuncCall>("token_present", std::move(token_args));

            std::vector<std::unique_ptr<Expr>> call_args;
            call_args.push_back(std::make_unique<Var>("Available"));
            auto call = std::make_unique<APIcall>(
                std::make_unique<FuncCall>("updateAvailability", std::move(call_args)),
                Response(HTTPResponseCode::OK_200, nullptr)
            );

            std::vector<std::unique_ptr<Expr>> post_args;
            post_args.push_back(std::make_unique<Var>("agentEmail"));
            post_args.push_back(std::make_unique<Var>("Available"));
            auto post = std::make_unique<FuncCall>("availability_set", std::move(post_args));

            apis.push_back(std::make_unique<API>(std::move(pre), std::move(call),
                         Response(HTTPResponseCode::OK_200, std::move(post))));
        }

        // -------- ViewAssignedOrdersOK --------
        {
            std::vector<std::unique_ptr<Expr>> token_args;
            token_args.push_back(std::make_unique<Var>("agentEmail"));
            auto pre = std::make_unique<FuncCall>("token_present", std::move(token_args));

            auto call = std::make_unique<APIcall>(
                std::make_unique<FuncCall>("viewAssignedOrders", std::vector<std::unique_ptr<Expr>>{}),
                Response(HTTPResponseCode::OK_200, nullptr)
            );

            auto post = std::make_unique<FuncCall>("result_is_assigned_order_list", std::vector<std::unique_ptr<Expr>>{});

            apis.push_back(std::make_unique<API>(std::move(pre), std::move(call),
                         Response(HTTPResponseCode::OK_200, std::move(post))));
        }

        // -------- UpdateOrderStatusOK(Order1, PickedUp) --------
        {
            std::vector<std::unique_ptr<Expr>> token_args;
            token_args.push_back(std::make_unique<Var>("agentEmail"));
            auto pre = std::make_unique<FuncCall>("token_present", std::move(token_args));

            std::vector<std::unique_ptr<Expr>> call_args;
            call_args.push_back(std::make_unique<Var>("Order1"));
            call_args.push_back(std::make_unique<Var>("PickedUp"));
            auto call = std::make_unique<APIcall>(
                std::make_unique<FuncCall>("updateOrderStatus", std::move(call_args)),
                Response(HTTPResponseCode::OK_200, nullptr)
            );

            std::vector<std::unique_ptr<Expr>> post_args;
            post_args.push_back(std::make_unique<Var>("Order1"));
            post_args.push_back(std::make_unique<Var>("PickedUp"));
            auto post = std::make_unique<FuncCall>("order_status_is", std::move(post_args));

            apis.push_back(std::make_unique<API>(std::move(pre), std::move(call),
                         Response(HTTPResponseCode::OK_200, std::move(post))));
        }

        // -------- UpdateOrderStatusOK(Order1, Delivered) --------
        {
            std::vector<std::unique_ptr<Expr>> token_args;
            token_args.push_back(std::make_unique<Var>("agentEmail"));
            auto pre = std::make_unique<FuncCall>("token_present", std::move(token_args));

            std::vector<std::unique_ptr<Expr>> call_args;
            call_args.push_back(std::make_unique<Var>("Order1"));
            call_args.push_back(std::make_unique<Var>("Delivered"));
            auto call = std::make_unique<APIcall>(
                std::make_unique<FuncCall>("updateOrderStatus", std::move(call_args)),
                Response(HTTPResponseCode::OK_200, nullptr)
            );

            std::vector<std::unique_ptr<Expr>> post_args;
            post_args.push_back(std::make_unique<Var>("Order1"));
            post_args.push_back(std::make_unique<Var>("Delivered"));
            auto post = std::make_unique<FuncCall>("order_status_is", std::move(post_args));

            apis.push_back(std::make_unique<API>(std::move(pre), std::move(call),
                         Response(HTTPResponseCode::OK_200, std::move(post))));
        }

        // -------- Symbol Table --------
        {
            SymbolTable *sym = new SymbolTable();
            sym->symtable.insert(Var("agentEmail"));
            sym->symtable.insert(Var("password"));
            sym->symtable.insert(Var("Available"));
            sym->symtable.insert(Var("Order1"));
            sym->symtable.insert(Var("PickedUp"));
            sym->symtable.insert(Var("Delivered"));
            root.children.push_back(sym);
        }
    }
};
