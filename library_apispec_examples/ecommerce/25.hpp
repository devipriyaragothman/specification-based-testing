#pragma once
#include <string>
#include <iostream>
#include <cassert>
#include <memory>
#include "../../ast.hpp"
#include "../../algo.hpp"

class ecommerce_example25 {
public:
    static void build(std::vector<std::unique_ptr<API>> &apis, SymbolTable &root) {

        // -------- AuthLoginOK --------
        std::vector<std::unique_ptr<Expr>> pre1_args;
        pre1_args.push_back(std::make_unique<Var>("email"));
        auto pre1 = std::make_unique<FuncCall>("in_users", std::move(pre1_args));

        std::vector<std::unique_ptr<Expr>> call1_args;
        call1_args.push_back(std::make_unique<Var>("email"));
        call1_args.push_back(std::make_unique<Var>("password"));
        auto call1 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("authLogin", std::move(call1_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post1_args;
        post1_args.push_back(std::make_unique<Var>("email"));
        auto post1 = std::make_unique<FuncCall>("authenticated", std::move(post1_args));

        apis.push_back(std::make_unique<API>(std::move(pre1), std::move(call1),
            Response(HTTPResponseCode::OK_200, std::move(post1))));

        // -------- BrowseCategoriesOK --------
        std::vector<std::unique_ptr<Expr>> token_args1;
        token_args1.push_back(std::make_unique<Var>("email"));
        auto pre2 = std::make_unique<FuncCall>("token_present", std::move(token_args1));

        auto call2 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("browseCategories", std::vector<std::unique_ptr<Expr>>{}),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        auto post2 = std::make_unique<FuncCall>("categories_listed", std::vector<std::unique_ptr<Expr>>{});
        apis.push_back(std::make_unique<API>(std::move(pre2), std::move(call2),
            Response(HTTPResponseCode::OK_200, std::move(post2))));

        // -------- ViewCategoryProductsOK(CategoryX) --------
        std::vector<std::unique_ptr<Expr>> token_args2;
        token_args2.push_back(std::make_unique<Var>("email"));
        auto pre3 = std::make_unique<FuncCall>("token_present", std::move(token_args2));

        std::vector<std::unique_ptr<Expr>> call3_args;
        call3_args.push_back(std::make_unique<Var>("CategoryX"));
        auto call3 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("viewCategoryProducts", std::move(call3_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        auto post3 = std::make_unique<FuncCall>("category_products_listed", std::vector<std::unique_ptr<Expr>>{});
        apis.push_back(std::make_unique<API>(std::move(pre3), std::move(call3),
            Response(HTTPResponseCode::OK_200, std::move(post3))));

        // -------- AddToWishlistOK(ProductA) --------
        std::vector<std::unique_ptr<Expr>> token_args3;
        token_args3.push_back(std::make_unique<Var>("email"));
        auto pre4 = std::make_unique<FuncCall>("token_present", std::move(token_args3));

        std::vector<std::unique_ptr<Expr>> call4_args;
        call4_args.push_back(std::make_unique<Var>("ProductA"));
        auto call4 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("addToWishlist", std::move(call4_args)),
            Response(HTTPResponseCode::CREATED_201, nullptr)
        );

        auto post4 = std::make_unique<FuncCall>("wishlist_item_added", std::vector<std::unique_ptr<Expr>>{});
        apis.push_back(std::make_unique<API>(std::move(pre4), std::move(call4),
            Response(HTTPResponseCode::CREATED_201, std::move(post4))));

        // -------- MoveWishlistToCartOK(ProductA) --------
        std::vector<std::unique_ptr<Expr>> token_args4;
        token_args4.push_back(std::make_unique<Var>("email"));
        auto pre5 = std::make_unique<FuncCall>("token_present", std::move(token_args4));

        std::vector<std::unique_ptr<Expr>> call5_args;
        call5_args.push_back(std::make_unique<Var>("ProductA"));
        auto call5 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("moveWishlistToCart", std::move(call5_args)),
            Response(HTTPResponseCode::CREATED_201, nullptr)
        );

        auto post5 = std::make_unique<FuncCall>("cart_item_added", std::vector<std::unique_ptr<Expr>>{});
        apis.push_back(std::make_unique<API>(std::move(pre5), std::move(call5),
            Response(HTTPResponseCode::CREATED_201, std::move(post5))));

        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        sym->symtable.insert(Var("email"));
        sym->symtable.insert(Var("password"));
        sym->symtable.insert(Var("CategoryX"));
        sym->symtable.insert(Var("ProductA"));
        root.children.push_back(sym);
    }
};
