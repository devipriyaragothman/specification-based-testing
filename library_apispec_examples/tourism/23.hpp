#pragma once
#include <string>
#include <iostream>
#include <cassert>
#include <memory>
#include "../ast.hpp"
#include "../algo.hpp"

class tourism_example23 {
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

        // -------- SearchToursOK(LocationY) --------
        std::vector<std::unique_ptr<Expr>> token_args1;
        token_args1.push_back(std::make_unique<Var>("email"));
        auto pre2 = std::make_unique<FuncCall>("token_present", std::move(token_args1));

        std::vector<std::unique_ptr<Expr>> call2_args;
        call2_args.push_back(std::make_unique<Var>("LocationY"));
        auto call2 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("searchTours", std::move(call2_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post2_vec;
        post2_vec.push_back(std::make_unique<Var>("LocationY"));
        auto post2 = std::make_unique<FuncCall>("result_is_tour_list_for_location", std::move(post2_vec));

        apis.push_back(std::make_unique<API>(std::move(pre2), std::move(call2),
            Response(HTTPResponseCode::OK_200, std::move(post2))));

        // -------- BookTourOK(TourY) --------
        std::vector<std::unique_ptr<Expr>> token_args2;
        token_args2.push_back(std::make_unique<Var>("email"));
        auto pre3 = std::make_unique<FuncCall>("token_present", std::move(token_args2));

        std::vector<std::unique_ptr<Expr>> call3_args;
        call3_args.push_back(std::make_unique<Var>("TourY"));
        auto call3 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("bookTour", std::move(call3_args)),
            Response(HTTPResponseCode::CREATED_201, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> booked_args;
        booked_args.push_back(std::make_unique<Var>("TourY"));
        booked_args.push_back(std::make_unique<Var>("email"));
        auto post3 = std::make_unique<FuncCall>("tour_booked", std::move(booked_args));

        apis.push_back(std::make_unique<API>(std::move(pre3), std::move(call3),
            Response(HTTPResponseCode::CREATED_201, std::move(post3))));

        // -------- CancelBookingOK(TourY) --------
        std::vector<std::unique_ptr<Expr>> token_args3;
        token_args3.push_back(std::make_unique<Var>("email"));
        auto pre4 = std::make_unique<FuncCall>("token_present", std::move(token_args3));

        std::vector<std::unique_ptr<Expr>> call4_args;
        call4_args.push_back(std::make_unique<Var>("TourY"));
        auto call4 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("cancelBooking", std::move(call4_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> cancel_args;
        cancel_args.push_back(std::make_unique<Var>("TourY"));
        cancel_args.push_back(std::make_unique<Var>("email"));
        auto post4 = std::make_unique<FuncCall>("booking_cancelled", std::move(cancel_args));

        apis.push_back(std::make_unique<API>(std::move(pre4), std::move(call4),
            Response(HTTPResponseCode::OK_200, std::move(post4))));

        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        sym->symtable.insert(Var("email"));
        sym->symtable.insert(Var("password"));
        sym->symtable.insert(Var("LocationY"));
        sym->symtable.insert(Var("TourY"));
        root.children.push_back(sym);
    }
};
