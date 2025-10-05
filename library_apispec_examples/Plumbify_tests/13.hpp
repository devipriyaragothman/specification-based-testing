#pragma once
#include <string>
#include <iostream>
#include <cassert>
#include <memory>
#include "../../ast.hpp"
#include "../../algo.hpp"

// Test string 13:
// AuthLoginOK(Customer), SubmitFeedbackOK(ComplaintID, Rating), ViewComplaintStatusOK

class plumbify_example13 {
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

        // -------- SubmitFeedbackOK(ComplaintID, Rating) --------
        std::vector<std::unique_ptr<Expr>> token_args1;
        token_args1.push_back(std::make_unique<Var>("customerEmail"));
        std::vector<std::unique_ptr<Expr>> pre2_args;
        pre2_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args1)));
        auto pre2 = std::make_unique<FuncCall>("and", std::move(pre2_args));

        std::vector<std::unique_ptr<Expr>> call2_args;
        call2_args.push_back(std::make_unique<Var>("complaintID"));
        call2_args.push_back(std::make_unique<Var>("rating"));
        auto call2 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("submitFeedback", std::move(call2_args)),
            Response(HTTPResponseCode::CREATED_201, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post2_args;
        post2_args.push_back(std::make_unique<Var>("complaintID"));
        post2_args.push_back(std::make_unique<Var>("rating"));
        auto post2 = std::make_unique<FuncCall>("feedback_recorded", std::move(post2_args));

        apis.push_back(std::make_unique<API>(std::move(pre2), std::move(call2),
                     Response(HTTPResponseCode::CREATED_201, std::move(post2))));

        // -------- ViewComplaintStatusOK --------
        std::vector<std::unique_ptr<Expr>> token_args2;
        token_args2.push_back(std::make_unique<Var>("customerEmail"));
        std::vector<std::unique_ptr<Expr>> pre3_args;
        pre3_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args2)));
        auto pre3 = std::make_unique<FuncCall>("and", std::move(pre3_args));

        auto call3 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("viewComplaintStatus", std::vector<std::unique_ptr<Expr>>{}),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        auto post3 = std::make_unique<FuncCall>("result_is_complaint_status", std::vector<std::unique_ptr<Expr>>{});

        apis.push_back(std::make_unique<API>(std::move(pre3), std::move(call3),
                     Response(HTTPResponseCode::OK_200, std::move(post3))));

        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        sym->symtable.insert(Var("customerEmail"));
        sym->symtable.insert(Var("password"));
        sym->symtable.insert(Var("complaintID"));
        sym->symtable.insert(Var("rating"));
        root.children.push_back(sym);
    }
};
