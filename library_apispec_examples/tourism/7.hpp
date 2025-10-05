#pragma once
#include <string>
#include <iostream>
#include <memory>
#include "../ast.hpp"
#include "../algo.hpp"

class tourism_example7 {
public:
    static void build(std::vector<std::unique_ptr<API>> &apis, SymbolTable &root) {
        // -------- RegisterUserOK --------
        std::vector<std::unique_ptr<Expr>> pre1_args;
        pre1_args.push_back(std::make_unique<Var>("email"));
        std::vector<std::unique_ptr<Expr>> dom_args;
        dom_args.push_back(std::make_unique<Var>("U"));
        pre1_args.push_back(std::make_unique<FuncCall>("dom", std::move(dom_args)));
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

        std::vector<std::unique_ptr<Expr>> post1_index_args;
        post1_index_args.push_back(std::make_unique<Var>("U"));
        auto u_prime = std::make_unique<FuncCall>("'", std::move(post1_index_args));

        std::vector<std::unique_ptr<Expr>> index1;
        index1.push_back(std::move(u_prime));
        index1.push_back(std::make_unique<Var>("email"));

        std::vector<std::unique_ptr<Expr>> post1_args;
        post1_args.push_back(std::make_unique<FuncCall>("[]", std::move(index1)));
        post1_args.push_back(std::make_unique<Var>("password"));
        auto post1 = std::make_unique<FuncCall>("=", std::move(post1_args));

        apis.push_back(std::make_unique<API>(std::move(pre1), std::move(call1),
                     Response(HTTPResponseCode::CREATED_201, std::move(post1))));

        // -------- RegisterUserFail -------- (duplicate email)
        std::vector<std::unique_ptr<Expr>> pre2_args;
        pre2_args.push_back(std::make_unique<Var>("email"));
        auto pre2 = std::make_unique<FuncCall>("in", std::move(pre2_args));

        std::vector<std::unique_ptr<Expr>> call2_args;
        call2_args.push_back(std::make_unique<Var>("email"));
        call2_args.push_back(std::make_unique<Var>("password"));
        call2_args.push_back(std::make_unique<Var>("firstName"));
        call2_args.push_back(std::make_unique<Var>("lastName"));
        auto call2 = std::make_unique<APIcall>(
            std::make_unique<FuncCall>("registerUser", std::move(call2_args)),
            Response(HTTPResponseCode::BAD_REQUEST_400, nullptr)
        );

        // No postcondition needed for failure
        apis.push_back(std::make_unique<API>(std::move(pre2), std::move(call2),
                     Response(HTTPResponseCode::BAD_REQUEST_400, nullptr)));

        // -------- Symbol Table --------
        SymbolTable *sym = new SymbolTable();
        sym->symtable.insert(Var("email"));
        sym->symtable.insert(Var("password"));
        sym->symtable.insert(Var("firstName"));
        sym->symtable.insert(Var("lastName"));
        root.children.push_back(sym);
    }
};
