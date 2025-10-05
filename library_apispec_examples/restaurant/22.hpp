#pragma once
#include <string>
#include <iostream>
#include <cassert>
#include <memory>
#include "../../ast.hpp"
#include "../../algo.hpp"

// Test string 22:
// LoginOK(ownerEmail), CreateRestaurantOK(RestaurantZ), AddMenuItemOK(ItemK), DeleteMenuItemOK(ItemK)

class restaurant_example22 {
public:
    static void build(std::vector<std::unique_ptr<API>> &apis, SymbolTable &root) {
        // -------- LoginOK(ownerEmail) --------
        std::vector<std::unique_ptr<Expr>> pre1_args;
        pre1_args.push_back(std::make_unique<Var>("ownerEmail"));
        auto pre1 = std::make_unique<FuncCall>("in", std::move(pre1_args));

        std::vector<std::unique_ptr<Expr>> call1_args;
        call1_args.push_back(std::make_unique<Var>("ownerEmail"));
        call1_args.push_back(std::make_unique<Var>("password"));
        auto call1 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("ownerLogin", std::move(call1_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post1_args;
        post1_args.push_back(std::make_unique<Var>("ownerEmail"));
        auto post1 = std::make_unique<FuncCall>("owner_authenticated", std::move(post1_args));

        apis.push_back(std::make_unique<API>(std::move(pre1), std::move(call1),
                     Response(HTTPResponseCode::OK_200, std::move(post1))));

        // -------- CreateRestaurantOK(RestaurantZ) --------
        std::vector<std::unique_ptr<Expr>> token_args1;
        token_args1.push_back(std::make_unique<Var>("ownerEmail"));
        std::vector<std::unique_ptr<Expr>> pre2_args;
        pre2_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args1)));
        auto pre2 = std::make_unique<FuncCall>("and", std::move(pre2_args));

        std::vector<std::unique_ptr<Expr>> call2_args;
        call2_args.push_back(std::make_unique<Var>("RestaurantZ"));
        auto call2 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("createRestaurant", std::move(call2_args)),
            Response(HTTPResponseCode::CREATED_201, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post2_args;
        post2_args.push_back(std::make_unique<Var>("RestaurantZ"));
        auto post2 = std::make_unique<FuncCall>("restaurant_created", std::move(post2_args));

        apis.push_back(std::make_unique<API>(std::move(pre2), std::move(call2),
                     Response(HTTPResponseCode::CREATED_201, std::move(post2))));

        // -------- AddMenuItemOK(ItemK) --------
        std::vector<std::unique_ptr<Expr>> token_args2;
        token_args2.push_back(std::make_unique<Var>("ownerEmail"));
        std::vector<std::unique_ptr<Expr>> pre3_args;
        pre3_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args2)));
        auto pre3 = std::make_unique<FuncCall>("and", std::move(pre3_args));

        std::vector<std::unique_ptr<Expr>> call3_args;
        call3_args.push_back(std::make_unique<Var>("ItemK"));
        auto call3 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("addMenuItem", std::move(call3_args)),
            Response(HTTPResponseCode::CREATED_201, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post3_args;
        post3_args.push_back(std::make_unique<Var>("ItemK"));
        auto post3 = std::make_unique<FuncCall>("menu_item_added", std::move(post3_args));

        apis.push_back(std::make_unique<API>(std::move(pre3), std::move(call3),
                     Response(HTTPResponseCode::CREATED_201, std::move(post3))));

        // -------- DeleteMenuItemOK(ItemK) --------
        std::vector<std::unique_ptr<Expr>> token_args3;
        token_args3.push_back(std::make_unique<Var>("ownerEmail"));
        std::vector<std::unique_ptr<Expr>> pre4_args;
        pre4_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args3)));
        auto pre4 = std::make_unique<FuncCall>("and", std::move(pre4_args));

        std::vector<std::unique_ptr<Expr>> call4_args;
        call4_args.push_back(std::make_unique<Var>("ItemK"));
        auto call4 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("deleteMenuItem", std::move(call4_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post4_args;
        post4_args.push_back(std::make_unique<Var>("ItemK"));
        auto post4 = std::make_unique<FuncCall>("menu_item_deleted", std::move(post4_args));

        apis.push_back(std::make_unique<API>(std::move(pre4), std::move(call4),
                     Response(HTTPResponseCode::OK_200, std::move(post4))));

        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        sym->symtable.insert(Var("ownerEmail"));
        sym->symtable.insert(Var("password"));
        sym->symtable.insert(Var("RestaurantZ"));
        sym->symtable.insert(Var("ItemK"));
        root.children.push_back(sym);
    }
};
