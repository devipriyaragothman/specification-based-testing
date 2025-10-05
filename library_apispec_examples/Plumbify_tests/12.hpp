#pragma once
#include <string>
#include <iostream>
#include <cassert>
#include <memory>
#include "../../ast.hpp"
#include "../../algo.hpp"

// Test string 12:
// AuthLoginOK(Customer), CustomerRejectSolutionOK(ComplaintID), ManagerReassignComplaintOK(ComplaintID, NewPlumberID)

class plumbify_example12 {
public:
    static void build(std::vector<std::unique_ptr<API>> &apis, SymbolTable &root) {
        // -------- AuthLoginOK(Customer) --------
        std::vector<std::unique_ptr<Expr>> pre1_args;
        pre1_args.push_back(std::make_unique<Var>("customerEmail"));
        auto pre1 = std::make_unique<FuncCall>("in", std::move(pre1_args));

        std::vector<std::unique_ptr<Expr>> call1_args;
        call1_args.push_back(std::make_unique<Var>("customerEmail"));
        call1_args.push_back(std::make_unique<Var>("password"));
        auto call1 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("authLogin", std::move(call1_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post1_args;
        post1_args.push_back(std::make_unique<Var>("customerEmail"));
        auto post1 = std::make_unique<FuncCall>("authenticated", std::move(post1_args));

        apis.push_back(std::make_unique<API>(std::move(pre1), std::move(call1),
                     Response(HTTPResponseCode::OK_200, std::move(post1))));

        // -------- CustomerRejectSolutionOK(ComplaintID) --------
        std::vector<std::unique_ptr<Expr>> token_args1;
        token_args1.push_back(std::make_unique<Var>("customerEmail"));
        std::vector<std::unique_ptr<Expr>> pre2_args;
        pre2_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args1)));
        auto pre2 = std::make_unique<FuncCall>("and", std::move(pre2_args));

        std::vector<std::unique_ptr<Expr>> call2_args;
        call2_args.push_back(std::make_unique<Var>("complaintID"));
        auto call2 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("rejectSolution", std::move(call2_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post2_args;
        post2_args.push_back(std::make_unique<Var>("complaintID"));
        auto post2 = std::make_unique<FuncCall>("solution_rejected", std::move(post2_args));

        apis.push_back(std::make_unique<API>(std::move(pre2), std::move(call2),
                     Response(HTTPResponseCode::OK_200, std::move(post2))));

        // -------- ManagerReassignComplaintOK(ComplaintID, NewPlumberID) --------
        std::vector<std::unique_ptr<Expr>> manager_token_args;
        manager_token_args.push_back(std::make_unique<Var>("managerEmail"));
        std::vector<std::unique_ptr<Expr>> pre3_args;
        pre3_args.push_back(std::make_unique<FuncCall>("token_present", std::move(manager_token_args)));
        auto pre3 = std::make_unique<FuncCall>("and", std::move(pre3_args));

        std::vector<std::unique_ptr<Expr>> call3_args;
        call3_args.push_back(std::make_unique<Var>("complaintID"));
        call3_args.push_back(std::make_unique<Var>("newPlumberID"));
        auto call3 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("reassignComplaint", std::move(call3_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post3_args;
        post3_args.push_back(std::make_unique<Var>("complaintID"));
        post3_args.push_back(std::make_unique<Var>("newPlumberID"));
        auto post3 = std::make_unique<FuncCall>("complaint_reassigned", std::move(post3_args));

        apis.push_back(std::make_unique<API>(std::move(pre3), std::move(call3),
                     Response(HTTPResponseCode::OK_200, std::move(post3))));

        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        sym->symtable.insert(Var("customerEmail"));
        sym->symtable.insert(Var("password"));
        sym->symtable.insert(Var("complaintID"));
        sym->symtable.insert(Var("managerEmail"));
        sym->symtable.insert(Var("newPlumberID"));
        root.children.push_back(sym);
    }
};
