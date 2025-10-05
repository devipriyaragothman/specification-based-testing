#pragma once
#include <string>
#include <iostream>
#include <cassert>
#include <memory>
#include "../../ast.hpp"
#include "../../algo.hpp"

// Test string 1:
// RegisterCustomerOK, AuthLoginOK(Customer), RaiseComplaintOK(LeakageIssue), ViewComplaintStatusOK

class plumbify_example1 {
public:
    static void build(std::vector<std::unique_ptr<API>> &apis, SymbolTable &root) {
        // -------- RegisterCustomerOK --------
        std::vector<std::unique_ptr<Expr>> pre1_args;
        pre1_args.push_back(std::make_unique<Var>("email"));
        std::vector<std::unique_ptr<Expr>> dom_args1;
        dom_args1.push_back(std::make_unique<Var>("Customers"));
        pre1_args.push_back(std::make_unique<FuncCall>("dom", std::move(dom_args1)));
        auto pre1 = std::make_unique<FuncCall>("not_in", std::move(pre1_args));

        std::vector<std::unique_ptr<Expr>> call1_args;
        call1_args.push_back(std::make_unique<Var>("email"));
        call1_args.push_back(std::make_unique<Var>("password"));
        auto call1 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("registerCustomer", std::move(call1_args)),
            Response(HTTPResponseCode::CREATED_201, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post1_args1;
        post1_args1.push_back(std::make_unique<Var>("Customers"));
        auto cust_prime = std::make_unique<FuncCall>("'", std::move(post1_args1));
        std::vector<std::unique_ptr<Expr>> index1;
        index1.push_back(std::move(cust_prime));
        index1.push_back(std::make_unique<Var>("email"));

        std::vector<std::unique_ptr<Expr>> post1_args;
        post1_args.push_back(std::make_unique<FuncCall>("[]", std::move(index1)));
        post1_args.push_back(std::make_unique<Var>("password"));
        auto post1 = std::make_unique<FuncCall>("=", std::move(post1_args));

        apis.push_back(std::make_unique<API>(std::move(pre1), std::move(call1),
                     Response(HTTPResponseCode::CREATED_201, std::move(post1))));

        // -------- AuthLoginOK(Customer) --------
        std::vector<std::unique_ptr<Expr>> pre2_args;
        pre2_args.push_back(std::make_unique<Var>("email"));
        auto pre2 = std::make_unique<FuncCall>("in", std::move(pre2_args));

        std::vector<std::unique_ptr<Expr>> call2_args;
        call2_args.push_back(std::make_unique<Var>("email"));
        call2_args.push_back(std::make_unique<Var>("password"));
        auto call2 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("authLogin", std::move(call2_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post2_args;
        post2_args.push_back(std::make_unique<Var>("email"));
        auto post2 = std::make_unique<FuncCall>("authenticated", std::move(post2_args));

        apis.push_back(std::make_unique<API>(std::move(pre2), std::move(call2),
                     Response(HTTPResponseCode::OK_200, std::move(post2))));

        // -------- RaiseComplaintOK(LeakageIssue) --------
        std::vector<std::unique_ptr<Expr>> token_args1;
        token_args1.push_back(std::make_unique<Var>("email"));
        std::vector<std::unique_ptr<Expr>> pre3_args;
        pre3_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args1)));
        auto pre3 = std::make_unique<FuncCall>("and", std::move(pre3_args));

        std::vector<std::unique_ptr<Expr>> call3_args;
        call3_args.push_back(std::make_unique<Var>("LeakageIssue"));
        auto call3 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("raiseComplaint", std::move(call3_args)),
            Response(HTTPResponseCode::CREATED_201, nullptr)
        );

        std::vector<std::unique_ptr<Expr>> post3_args;
        post3_args.push_back(std::make_unique<Var>("complaintID"));
        auto post3 = std::make_unique<FuncCall>("complaint_raised", std::move(post3_args));

        apis.push_back(std::make_unique<API>(std::move(pre3), std::move(call3),
                     Response(HTTPResponseCode::CREATED_201, std::move(post3))));

        // -------- ViewComplaintStatusOK --------
        std::vector<std::unique_ptr<Expr>> token_args2;
        token_args2.push_back(std::make_unique<Var>("email"));
        std::vector<std::unique_ptr<Expr>> pre4_args;
        pre4_args.push_back(std::make_unique<FuncCall>("token_present", std::move(token_args2)));
        auto pre4 = std::make_unique<FuncCall>("and", std::move(pre4_args));

        std::vector<std::unique_ptr<Expr>> call4_args;
        call4_args.push_back(std::make_unique<Var>("complaintID"));
        auto call4 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("viewComplaintStatus", std::move(call4_args)),
            Response(HTTPResponseCode::OK_200, nullptr)
        );

        auto post4 = std::make_unique<FuncCall>("result_is_complaint_status", std::vector<std::unique_ptr<Expr>>{});
        apis.push_back(std::make_unique<API>(std::move(pre4), std::move(call4),
                     Response(HTTPResponseCode::OK_200, std::move(post4)))); 

        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        sym->symtable.insert(Var("email"));
        sym->symtable.insert(Var("password"));
        sym->symtable.insert(Var("complaintID"));
        sym->symtable.insert(Var("LeakageIssue"));
        root.children.push_back(sym);
    }
};
