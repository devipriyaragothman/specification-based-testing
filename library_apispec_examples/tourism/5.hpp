#pragma once
#include <string>
#include <iostream>
#include <cassert>
#include <memory>
#include "../ast.hpp"
#include "../algo.hpp"

class tourism_example5 {
public:
    static void build(std::vector<std::unique_ptr<API>> &apis, SymbolTable &root) {
        // -------- RegisterOK --------
        std::vector<std::unique_ptr<Expr>> pre1_args;
        pre1_args.push_back(std::make_unique<Var>("email"));
        auto pre1 = std::make_unique<FuncCall>("NotHasAccount", std::move(pre1_args));

        std::vector<std::unique_ptr<Expr>> call1_args;
        call1_args.push_back(std::make_unique<Var>("email"));
        auto call1_func = std::make_unique<FuncCall>("Register", std::move(call1_args));
        auto call1 = std::make_unique<APIcall>(std::move(call1_func), Response(HTTPResponseCode::CREATED_201, nullptr));

        std::vector<std::unique_ptr<Expr>> post1_args;
        post1_args.push_back(std::make_unique<Var>("email"));
        auto post1 = std::make_unique<FuncCall>("HasAccount", std::move(post1_args));

        apis.push_back(std::make_unique<API>(std::move(pre1), std::move(call1),
                     Response(HTTPResponseCode::CREATED_201, std::move(post1))));

        // -------- AuthenticateOK --------
        std::vector<std::unique_ptr<Expr>> pre2_args;
        pre2_args.push_back(std::make_unique<Var>("email"));
        auto pre2 = std::make_unique<FuncCall>("HasAccount", std::move(pre2_args));

        std::vector<std::unique_ptr<Expr>> call2_args;
        call2_args.push_back(std::make_unique<Var>("email"));
        auto call2_func = std::make_unique<FuncCall>("Authenticate", std::move(call2_args));
        auto call2 = std::make_unique<APIcall>(std::move(call2_func), Response(HTTPResponseCode::OK_200, nullptr));

        std::vector<std::unique_ptr<Expr>> post2_args;
        post2_args.push_back(std::make_unique<Var>("email"));
        auto post2 = std::make_unique<FuncCall>("Authenticated", std::move(post2_args));

        apis.push_back(std::make_unique<API>(std::move(pre2), std::move(call2),
                     Response(HTTPResponseCode::OK_200, std::move(post2))));

        // -------- ViewAllToursOK --------
        auto pre3 = std::make_unique<FuncCall>("IsAuthenticated", std::vector<std::unique_ptr<Expr>>{});

        auto call3_func = std::make_unique<FuncCall>("ViewAllTours", std::vector<std::unique_ptr<Expr>>{});
        auto call3 = std::make_unique<APIcall>(std::move(call3_func), Response(HTTPResponseCode::OK_200, nullptr));

        auto post3 = std::make_unique<FuncCall>("ToursFetched", std::vector<std::unique_ptr<Expr>>{});

        apis.push_back(std::make_unique<API>(std::move(pre3), std::move(call3),
                     Response(HTTPResponseCode::OK_200, std::move(post3))));

        // -------- BookTourOK(TourZ) --------
        std::vector<std::unique_ptr<Expr>> pre4_args;
        pre4_args.push_back(std::make_unique<Var>("TourZ"));
        auto pre4 = std::make_unique<FuncCall>("CanBook", std::move(pre4_args));

        std::vector<std::unique_ptr<Expr>> call4_args;
        call4_args.push_back(std::make_unique<Var>("TourZ"));
        auto call4_func = std::make_unique<FuncCall>("BookTour", std::move(call4_args));
        auto call4 = std::make_unique<APIcall>(std::move(call4_func), Response(HTTPResponseCode::CREATED_201, nullptr));

        std::vector<std::unique_ptr<Expr>> post4_args;
        post4_args.push_back(std::make_unique<Var>("TourZ"));
        auto post4 = std::make_unique<FuncCall>("TourBooked", std::move(post4_args));

        apis.push_back(std::make_unique<API>(std::move(pre4), std::move(call4),
                     Response(HTTPResponseCode::CREATED_201, std::move(post4))));

        // -------- CancelBookingOK(TourZ) --------
        std::vector<std::unique_ptr<Expr>> pre5_args;
        pre5_args.push_back(std::make_unique<Var>("TourZ"));
        auto pre5 = std::make_unique<FuncCall>("BookingExists", std::move(pre5_args));

        std::vector<std::unique_ptr<Expr>> call5_args;
        call5_args.push_back(std::make_unique<Var>("TourZ"));
        auto call5_func = std::make_unique<FuncCall>("CancelBooking", std::move(call5_args));
        auto call5 = std::make_unique<APIcall>(std::move(call5_func), Response(HTTPResponseCode::OK_200, nullptr));

        std::vector<std::unique_ptr<Expr>> post5_args;
        post5_args.push_back(std::make_unique<Var>("TourZ"));
        auto post5 = std::make_unique<FuncCall>("BookingCancelled", std::move(post5_args));

        apis.push_back(std::make_unique<API>(std::move(pre5), std::move(call5),
                     Response(HTTPResponseCode::OK_200, std::move(post5))));

        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        sym->symtable.insert(Var("email"));
        sym->symtable.insert(Var("TourZ"));
        root.children.push_back(sym);
    }
};
