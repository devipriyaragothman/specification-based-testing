#pragma once
#include <string>
#include <iostream>
#include <memory>
#include "../../ast.hpp"
#include "../../algo.hpp"

class ecommerce_example6 {
public:
    static void build(std::vector<std::unique_ptr<API>> &apis, SymbolTable &root) {
        // -------- AuthenticateOK --------
        {
            std::vector<std::unique_ptr<Expr>> pre_args;
            pre_args.push_back(std::make_unique<Var>("email"));

            std::vector<std::unique_ptr<Expr>> call_args;
            call_args.push_back(std::make_unique<Var>("email"));
            call_args.push_back(std::make_unique<Var>("password"));

            std::vector<std::unique_ptr<Expr>> post_args;
            post_args.push_back(std::make_unique<Var>("email"));

            apis.push_back(std::make_unique<API>(
                std::make_unique<FuncCall>("in", std::move(pre_args)),
                std::make_unique<APIcall>(
                    std::make_unique<FuncCall>("authLogin", std::move(call_args)),
                    Response(HTTPResponseCode::OK_200, nullptr)
                ),
                Response(
                    HTTPResponseCode::OK_200,
                    std::make_unique<FuncCall>("authenticated", std::move(post_args))
                )
            ));
        }

        // -------- ViewCartOK (Cart is Empty) --------
        {
            std::vector<std::unique_ptr<Expr>> pre_args;
            std::vector<std::unique_ptr<Expr>> inner_args;
            inner_args.push_back(std::make_unique<Var>("email"));
            pre_args.push_back(std::make_unique<FuncCall>("token_present", std::move(inner_args)));

            apis.push_back(std::make_unique<API>(
                std::make_unique<FuncCall>("and", std::move(pre_args)),
                std::make_unique<APIcall>(
                    std::make_unique<FuncCall>("viewCart", std::vector<std::unique_ptr<Expr>>{}),
                    Response(HTTPResponseCode::OK_200, nullptr)
                ),
                Response(
                    HTTPResponseCode::OK_200,
                    std::make_unique<FuncCall>("cart_is_empty", std::vector<std::unique_ptr<Expr>>{})
                )
            ));
        }

        // -------- PlaceOrderBlocked (Empty Cart) --------
        {
            std::vector<std::unique_ptr<Expr>> pre_args;
            std::vector<std::unique_ptr<Expr>> token_args;
            token_args.push_back(std::make_unique<Var>("email"));
            pre_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args)));
            pre_args.push_back(std::make_unique<FuncCall>("cart_is_empty", std::vector<std::unique_ptr<Expr>>{}));

            std::vector<std::unique_ptr<Expr>> call_args;
            call_args.push_back(std::make_unique<Var>("address"));
            call_args.push_back(std::make_unique<Var>("paymentMethod"));

            apis.push_back(std::make_unique<API>(
                std::make_unique<FuncCall>("and", std::move(pre_args)),
                std::make_unique<APIcall>(
                    std::make_unique<FuncCall>("placeOrder", std::move(call_args)),
                    Response(HTTPResponseCode::OK_200, nullptr)
                ),
                Response(
                    HTTPResponseCode::OK_200,
                    std::make_unique<FuncCall>("order_failed_empty_cart", std::vector<std::unique_ptr<Expr>>{})
                )
            ));
        }

        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        sym->symtable.insert(Var("email"));
        sym->symtable.insert(Var("password"));
        sym->symtable.insert(Var("address"));
        sym->symtable.insert(Var("paymentMethod"));
        root.children.push_back(sym);
    }
};
