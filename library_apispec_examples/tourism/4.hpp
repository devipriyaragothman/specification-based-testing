#pragma once
#include <string>
#include <iostream>
#include <cassert>
#include <memory>
#include "../ast.hpp"
#include "../algo.hpp"

class tourism_example4 {
public:
    static void build(std::vector<std::unique_ptr<API>> &apis, SymbolTable &root) {
        // -------- AuthenticateOK --------
        std::vector<std::unique_ptr<Expr>> pre1_args;
        pre1_args.push_back(std::make_unique<Var>("email"));
        auto pre1 = std::make_unique<FuncCall>("in", std::move(pre1_args));

        std::vector<std::unique_ptr<Expr>> call1_args;
        call1_args.push_back(std::make_unique<Var>("email"));
        call1_args.push_back(std::make_unique<Var>("password"));
        auto call1 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("authenticate", std::move(call1_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post1_args;
        post1_args.push_back(std::make_unique<Var>("email"));
        auto post1 = std::make_unique<FuncCall>("authenticated", std::move(post1_args));

        apis.push_back(std::make_unique<API>(std::move(pre1), std::move(call1),
                     Response(HTTPResponseCode::OK_200, std::move(post1))));

        // -------- ViewAllToursOK --------
        std::vector<std::unique_ptr<Expr>> token_args1;
        token_args1.push_back(std::make_unique<Var>("email"));
        std::vector<std::unique_ptr<Expr>> pre2_args;
        pre2_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args1)));
        auto pre2 = std::make_unique<FuncCall>("and", std::move(pre2_args));

        auto call2 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("viewAllTours", std::vector<std::unique_ptr<Expr>>{}),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        auto post2 = std::make_unique<FuncCall>("result_is_tour_list", std::vector<std::unique_ptr<Expr>>{});
        apis.push_back(std::make_unique<API>(std::move(pre2), std::move(call2),
                     Response(HTTPResponseCode::OK_200, std::move(post2))));

        // -------- BookTourOK(TourX) --------
        std::vector<std::unique_ptr<Expr>> token_args2;
        token_args2.push_back(std::make_unique<Var>("email"));
        std::vector<std::unique_ptr<Expr>> pre3_args;
        pre3_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args2)));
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

        apis.push_back(std::make_unique<API>(std::move(pre3), std::move(call3),
                     Response(HTTPResponseCode::CREATED_201, std::move(post3))));

        // -------- CancelTourOK(TourX) --------
        std::vector<std::unique_ptr<Expr>> pre4_args;
        std::vector<std::unique_ptr<Expr>> booked_args2;
        booked_args2.push_back(std::make_unique<Var>("TourX"));
        booked_args2.push_back(std::make_unique<Var>("email"));
        pre4_args.push_back(std::make_unique<FuncCall>("tour_booked", std::move(booked_args2)));
        auto pre4 = std::make_unique<FuncCall>("=", std::move(pre4_args));

        std::vector<std::unique_ptr<Expr>> call4_args;
        call4_args.push_back(std::make_unique<Var>("TourX"));
        auto call4 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("cancelTour", std::move(call4_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> cancel_args;
        cancel_args.push_back(std::make_unique<Var>("TourX"));
        cancel_args.push_back(std::make_unique<Var>("email"));
        std::vector<std::unique_ptr<Expr>> post4_args;
        post4_args.push_back(std::make_unique<FuncCall>("tour_cancelled", std::move(cancel_args)));
        auto post4 = std::make_unique<FuncCall>("=", std::move(post4_args));

        apis.push_back(std::make_unique<API>(std::move(pre4), std::move(call4),
                     Response(HTTPResponseCode::OK_200, std::move(post4))));

        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        sym->symtable.insert(Var("email"));
        sym->symtable.insert(Var("password"));
        sym->symtable.insert(Var("TourX"));
        root.children.push_back(sym);
    }
};
