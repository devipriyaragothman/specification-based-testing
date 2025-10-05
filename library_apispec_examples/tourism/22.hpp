#pragma once
#include <string>
#include <iostream>
#include <cassert>
#include <memory>
#include "../ast.hpp"
#include "../algo.hpp"

class tourism_example22 {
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

        apis.push_back(std::make_unique<API>(
            std::move(pre1), std::move(call1),
            Response(HTTPResponseCode::CREATED_201, std::move(post1))
        ));

        // -------- AuthenticateOK --------
        std::vector<std::unique_ptr<Expr>> pre2_args;
        pre2_args.push_back(std::make_unique<Var>("email"));
        auto pre2 = std::make_unique<FuncCall>("in", std::move(pre2_args));

        std::vector<std::unique_ptr<Expr>> call2_args;
        call2_args.push_back(std::make_unique<Var>("email"));
        call2_args.push_back(std::make_unique<Var>("password"));
        auto call2 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("authenticate", std::move(call2_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post2_args;
        post2_args.push_back(std::make_unique<Var>("email"));
        auto post2 = std::make_unique<FuncCall>("authenticated", std::move(post2_args));

        apis.push_back(std::make_unique<API>(
            std::move(pre2), std::move(call2),
            Response(HTTPResponseCode::OK_200, std::move(post2))
        ));

        // -------- BookTourOK(TourX) --------
        std::vector<std::unique_ptr<Expr>> token_args3;
        token_args3.push_back(std::make_unique<Var>("email"));
        std::vector<std::unique_ptr<Expr>> pre3_args;
        pre3_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args3)));
        auto pre3 = std::make_unique<FuncCall>("and", std::move(pre3_args));

        std::vector<std::unique_ptr<Expr>> call3_args;
        call3_args.push_back(std::make_unique<Var>("TourX"));
        auto call3 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("bookTour", std::move(call3_args)),
            Response(HTTPResponseCode::CREATED_201, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> booked_args;
        booked_args.push_back(std::make_unique<Var>("TourX"));
        booked_args.push_back(std::make_unique<Var>("email"));
        std::vector<std::unique_ptr<Expr>> post3_args;
        post3_args.push_back(std::make_unique<FuncCall>("tour_booked", std::move(booked_args)));
        auto post3 = std::make_unique<FuncCall>("=", std::move(post3_args));

        apis.push_back(std::make_unique<API>(
            std::move(pre3), std::move(call3),
            Response(HTTPResponseCode::CREATED_201, std::move(post3))
        ));

        // -------- SubmitReviewOK(TourX, ReviewX) --------
        std::vector<std::unique_ptr<Expr>> token_args4;
        token_args4.push_back(std::make_unique<Var>("email"));

        std::vector<std::unique_ptr<Expr>> tour_exists_args;
        tour_exists_args.push_back(std::make_unique<Var>("TourX"));

        std::vector<std::unique_ptr<Expr>> pre4_args;
        pre4_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args4)));
        pre4_args.push_back(std::make_unique<FuncCall>("tour_exists", std::move(tour_exists_args)));
        auto pre4 = std::make_unique<FuncCall>("and", std::move(pre4_args));

        std::vector<std::unique_ptr<Expr>> call4_args;
        call4_args.push_back(std::make_unique<Var>("TourX"));
        call4_args.push_back(std::make_unique<Var>("ReviewX"));
        auto call4 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("submitReview", std::move(call4_args)),
            Response(HTTPResponseCode::CREATED_201, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post4_args;
        post4_args.push_back(std::make_unique<Var>("TourX"));
        post4_args.push_back(std::make_unique<Var>("ReviewX"));
        auto post4 = std::make_unique<FuncCall>("review_added", std::move(post4_args));

        apis.push_back(std::make_unique<API>(
            std::move(pre4), std::move(call4),
            Response(HTTPResponseCode::CREATED_201, std::move(post4))
        ));

        // -------- AddToWishlistOK(TourX) --------
        std::vector<std::unique_ptr<Expr>> token_args5;
        token_args5.push_back(std::make_unique<Var>("email"));
        std::vector<std::unique_ptr<Expr>> pre5_args;
        pre5_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args5)));
        auto pre5 = std::make_unique<FuncCall>("and", std::move(pre5_args));

        std::vector<std::unique_ptr<Expr>> call5_args;
        call5_args.push_back(std::make_unique<Var>("TourX"));
        auto call5 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("addToWishlist", std::move(call5_args)),
            Response(HTTPResponseCode::CREATED_201, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post5_args;
        post5_args.push_back(std::make_unique<Var>("TourX"));
        post5_args.push_back(std::make_unique<Var>("email"));
        auto post5 = std::make_unique<FuncCall>("wishlist_added", std::move(post5_args));

        apis.push_back(std::make_unique<API>(
            std::move(pre5), std::move(call5),
            Response(HTTPResponseCode::CREATED_201, std::move(post5))
        ));

        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        sym->symtable.insert(Var("email"));
        sym->symtable.insert(Var("password"));
        sym->symtable.insert(Var("firstName"));
        sym->symtable.insert(Var("lastName"));
        sym->symtable.insert(Var("TourX"));
        sym->symtable.insert(Var("ReviewX"));
        root.children.push_back(sym);
    }
};
