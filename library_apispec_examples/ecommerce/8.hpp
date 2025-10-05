#pragma once
#include <string>
#include <iostream>
#include <memory>
#include "../../ast.hpp"
#include "../../algo.hpp"

class ecommerce_example8 {
public:
    static void build(std::vector<std::unique_ptr<API>> &apis, SymbolTable &root) {
        using namespace std;

        // -------- AuthLoginOK --------
        {
            vector<unique_ptr<Expr>> pre_args;
            pre_args.push_back(make_unique<Var>("email"));
            auto pre = make_unique<FuncCall>("in", std::move(pre_args));

            vector<unique_ptr<Expr>> call_args;
            call_args.push_back(make_unique<Var>("email"));
            call_args.push_back(make_unique<Var>("password"));
            auto call = make_unique<APIcall>(
                make_unique<FuncCall>("authLogin", std::move(call_args)),
                Response(HTTPResponseCode::OK_200, nullptr)
            );

            vector<unique_ptr<Expr>> post_args;
            post_args.push_back(make_unique<Var>("email"));
            auto post = make_unique<FuncCall>("authenticated", std::move(post_args));

            apis.push_back(make_unique<API>(std::move(pre), std::move(call),
                Response(HTTPResponseCode::OK_200, std::move(post))));
        }

        // -------- BrowseProductsOK --------
        {
            vector<unique_ptr<Expr>> token_args;
            token_args.push_back(make_unique<Var>("email"));
            vector<unique_ptr<Expr>> pre_args;
            pre_args.push_back(make_unique<FuncCall>("token_present", std::move(token_args)));
            auto pre = make_unique<FuncCall>("and", std::move(pre_args));

            auto call = make_unique<APIcall>(
                make_unique<FuncCall>("browseProducts", vector<unique_ptr<Expr>>{}),
                Response(HTTPResponseCode::OK_200, nullptr)
            );

            auto post = make_unique<FuncCall>("result_is_product_list", vector<unique_ptr<Expr>>{});
            apis.push_back(make_unique<API>(std::move(pre), std::move(call),
                Response(HTTPResponseCode::OK_200, std::move(post))));
        }

        // -------- AddToCartOK(ProductZ) --------
        {
            vector<unique_ptr<Expr>> token_args;
            token_args.push_back(make_unique<Var>("email"));
            vector<unique_ptr<Expr>> pre_args;
            pre_args.push_back(make_unique<FuncCall>("token_present", std::move(token_args)));
            auto pre = make_unique<FuncCall>("and", std::move(pre_args));

            vector<unique_ptr<Expr>> call_args;
            call_args.push_back(make_unique<Var>("ProductZ"));
            call_args.push_back(make_unique<Var>("quantity"));
            auto call = make_unique<APIcall>(
                make_unique<FuncCall>("addToCart", std::move(call_args)),
                Response(HTTPResponseCode::CREATED_201, nullptr)
            );

            vector<unique_ptr<Expr>> cart_args;
            cart_args.push_back(make_unique<Var>("ProductZ"));
            cart_args.push_back(make_unique<Var>("email"));
            vector<unique_ptr<Expr>> post_args;
            post_args.push_back(make_unique<FuncCall>("product_in_cart", std::move(cart_args)));
            auto post = make_unique<FuncCall>("=", std::move(post_args));

            apis.push_back(make_unique<API>(std::move(pre), std::move(call),
                Response(HTTPResponseCode::CREATED_201, std::move(post))));
        }

        // -------- ViewCartOK --------
        {
            vector<unique_ptr<Expr>> token_args;
            token_args.push_back(make_unique<Var>("email"));
            vector<unique_ptr<Expr>> pre_args;
            pre_args.push_back(make_unique<FuncCall>("token_present", std::move(token_args)));
            auto pre = make_unique<FuncCall>("and", std::move(pre_args));

            auto call = make_unique<APIcall>(
                make_unique<FuncCall>("viewCart", vector<unique_ptr<Expr>>{}),
                Response(HTTPResponseCode::OK_200, nullptr)
            );

            auto post = make_unique<FuncCall>("result_is_cart_summary", vector<unique_ptr<Expr>>{});
            apis.push_back(make_unique<API>(std::move(pre), std::move(call),
                Response(HTTPResponseCode::OK_200, std::move(post))));
        }

        // -------- PlaceOrderOK(OrderZ) --------
        {
            vector<unique_ptr<Expr>> token_args;
            token_args.push_back(make_unique<Var>("email"));
            vector<unique_ptr<Expr>> pre_args;
            pre_args.push_back(make_unique<FuncCall>("token_present", std::move(token_args)));
            pre_args.push_back(make_unique<FuncCall>("cart_not_empty", vector<unique_ptr<Expr>>{}));
            auto pre = make_unique<FuncCall>("and", std::move(pre_args));

            vector<unique_ptr<Expr>> call_args;
            call_args.push_back(make_unique<Var>("address"));
            call_args.push_back(make_unique<Var>("paymentMethod"));
            auto call = make_unique<APIcall>(
                make_unique<FuncCall>("placeOrder", std::move(call_args)),
                Response(HTTPResponseCode::CREATED_201, nullptr)
            );

            vector<unique_ptr<Expr>> order_args;
            order_args.push_back(make_unique<Var>("OrderZ"));
            order_args.push_back(make_unique<Var>("email"));
            vector<unique_ptr<Expr>> post_args;
            post_args.push_back(make_unique<FuncCall>("order_placed", std::move(order_args)));
            auto post = make_unique<FuncCall>("=", std::move(post_args));

            apis.push_back(make_unique<API>(std::move(pre), std::move(call),
                Response(HTTPResponseCode::CREATED_201, std::move(post))));
        }

        // -------- ViewOrdersOK --------
        {
            vector<unique_ptr<Expr>> token_args;
            token_args.push_back(make_unique<Var>("email"));
            vector<unique_ptr<Expr>> pre_args;
            pre_args.push_back(make_unique<FuncCall>("token_present", std::move(token_args)));
            auto pre = make_unique<FuncCall>("and", std::move(pre_args));

            auto call = make_unique<APIcall>(
                make_unique<FuncCall>("viewOrders", vector<unique_ptr<Expr>>{}),
                Response(HTTPResponseCode::OK_200, nullptr)
            );

            auto post = make_unique<FuncCall>("result_is_order_list", vector<unique_ptr<Expr>>{});
            apis.push_back(make_unique<API>(std::move(pre), std::move(call),
                Response(HTTPResponseCode::OK_200, std::move(post))));
        }

        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        sym->symtable.insert(Var("email"));
        sym->symtable.insert(Var("password"));
        sym->symtable.insert(Var("ProductZ"));
        sym->symtable.insert(Var("quantity"));
        sym->symtable.insert(Var("address"));
        sym->symtable.insert(Var("paymentMethod"));
        sym->symtable.insert(Var("OrderZ"));
        root.children.push_back(sym);
    }
};
