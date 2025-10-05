#pragma once
#include <string>
#include <iostream>
#include <memory>
#include "../../ast.hpp"
#include "../../algo.hpp"

class ecommerce_example7 {
public:
    static void build(std::vector<std::unique_ptr<API>> &apis, SymbolTable &root) {
        // ---------- AuthenticateOK ----------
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

        // ---------- AddToCartOK(ProductY) ----------
        {
            std::vector<std::unique_ptr<Expr>> pre_args;
            std::vector<std::unique_ptr<Expr>> inner_args;
            inner_args.push_back(std::make_unique<Var>("email"));
            pre_args.push_back(std::make_unique<FuncCall>("token_present", std::move(inner_args)));

            std::vector<std::unique_ptr<Expr>> call_args;
            call_args.push_back(std::make_unique<Var>("ProductY"));
            call_args.push_back(std::make_unique<Var>("quantity"));

            std::vector<std::unique_ptr<Expr>> post_args;
            std::vector<std::unique_ptr<Expr>> inner_post;
            inner_post.push_back(std::make_unique<Var>("ProductY"));
            inner_post.push_back(std::make_unique<Var>("email"));
            post_args.push_back(std::make_unique<FuncCall>("product_in_cart", std::move(inner_post)));

            apis.push_back(std::make_unique<API>(
                std::make_unique<FuncCall>("and", std::move(pre_args)),
                std::make_unique<APIcall>(
                    std::make_unique<FuncCall>("addToCart", std::move(call_args)),
                    Response(HTTPResponseCode::CREATED_201, nullptr)
                ),
                Response(
                    HTTPResponseCode::CREATED_201,
                    std::make_unique<FuncCall>("=", std::move(post_args))
                )
            ));
        }

        // ---------- ViewCartOK ----------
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
                    std::make_unique<FuncCall>("result_is_cart_summary", std::vector<std::unique_ptr<Expr>>{})
                )
            ));
        }

        // ---------- PlaceOrderOK(OrderZ) ----------
        {
            std::vector<std::unique_ptr<Expr>> pre_args;
            std::vector<std::unique_ptr<Expr>> inner1;
            inner1.push_back(std::make_unique<Var>("email"));
            pre_args.push_back(std::make_unique<FuncCall>("token_present", std::move(inner1)));

            std::vector<std::unique_ptr<Expr>> inner2;
            pre_args.push_back(std::make_unique<FuncCall>("cart_not_empty", std::move(inner2)));

            std::vector<std::unique_ptr<Expr>> call_args;
            call_args.push_back(std::make_unique<Var>("address"));
            call_args.push_back(std::make_unique<Var>("paymentMethod"));

            std::vector<std::unique_ptr<Expr>> post_args;
            std::vector<std::unique_ptr<Expr>> post_inner;
            post_inner.push_back(std::make_unique<Var>("OrderZ"));
            post_inner.push_back(std::make_unique<Var>("email"));
            post_args.push_back(std::make_unique<FuncCall>("order_placed", std::move(post_inner)));

            apis.push_back(std::make_unique<API>(
                std::make_unique<FuncCall>("and", std::move(pre_args)),
                std::make_unique<APIcall>(
                    std::make_unique<FuncCall>("placeOrder", std::move(call_args)),
                    Response(HTTPResponseCode::OK_200, nullptr)
                ),
                Response(
                    HTTPResponseCode::OK_200,
                    std::make_unique<FuncCall>("=", std::move(post_args))
                )
            ));
        }

        // ---------- ViewOrdersOK ----------
        {
            std::vector<std::unique_ptr<Expr>> pre_args;
            std::vector<std::unique_ptr<Expr>> inner_args;
            inner_args.push_back(std::make_unique<Var>("email"));
            pre_args.push_back(std::make_unique<FuncCall>("token_present", std::move(inner_args)));

            apis.push_back(std::make_unique<API>(
                std::make_unique<FuncCall>("and", std::move(pre_args)),
                std::make_unique<APIcall>(
                    std::make_unique<FuncCall>("viewOrders", std::vector<std::unique_ptr<Expr>>{}),
                    Response(HTTPResponseCode::OK_200, nullptr)
                ),
                Response(
                    HTTPResponseCode::OK_200,
                    std::make_unique<FuncCall>("result_is_order_list", std::vector<std::unique_ptr<Expr>>{})
                )
            ));
        }

        // ---------- Symbol Table ----------
        SymbolTable *sym = new SymbolTable();
        sym->symtable.insert(Var("email"));
        sym->symtable.insert(Var("password"));
        sym->symtable.insert(Var("ProductY"));
        sym->symtable.insert(Var("quantity"));
        sym->symtable.insert(Var("address"));
        sym->symtable.insert(Var("paymentMethod"));
        sym->symtable.insert(Var("OrderZ"));
        root.children.push_back(sym);
    }
};
