#pragma once
#include <string>
#include <iostream>
#include <memory>
#include "../ast.hpp"
#include "../algo.hpp"

class tourism_example8 {
public:
    static void build(std::vector<std::unique_ptr<API>> &apis, SymbolTable &root) {
        // -------- ViewAllToursOK --------
        auto call1 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("viewAllTours", std::vector<std::unique_ptr<Expr>>{}),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        auto post1 = std::make_unique<FuncCall>("result_is_tour_list", std::vector<std::unique_ptr<Expr>>{});
        apis.push_back(std::make_unique<API>(
            std::make_unique<FuncCall>("true", std::vector<std::unique_ptr<Expr>>{}),  // dummy precondition
            std::move(call1),
            Response(HTTPResponseCode::OK_200, std::move(post1))
        ));

        // -------- BookTourFail(TourX) --------
        std::vector<std::unique_ptr<Expr>> call2_args;
        call2_args.push_back(std::make_unique<Var>("TourX"));
        auto call2 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("bookTour", std::move(call2_args)),
            Response(HTTPResponseCode::BAD_REQUEST_400, nullptr)
        );

        apis.push_back(std::make_unique<API>(
            std::make_unique<FuncCall>("true", std::vector<std::unique_ptr<Expr>>{}),  // dummy precondition
            std::move(call2),
            Response(HTTPResponseCode::BAD_REQUEST_400, nullptr)
        ));

        // -------- Symbol Table --------
        SymbolTable* sym = new SymbolTable();
        sym->symtable.insert(Var("TourX"));
        root.children.push_back(sym);
    }
};
