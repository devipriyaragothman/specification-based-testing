#include <iostream>
#include <memory>
#include <vector>
#include "../../ast.hpp"
#include "../../algo.hpp"

using namespace std;

class foodapp_flow {
public:
    static void build(vector<unique_ptr<API>> &apis, SymbolTable &root) {
        // -------- RegisterUserOK --------
        vector<unique_ptr<Expr>> pre1_args;
        pre1_args.push_back(make_unique<Var>("username"));
        vector<unique_ptr<Expr>> dom_args;
        dom_args.push_back(make_unique<Var>("U"));
        pre1_args.push_back(make_unique<FuncCall>("dom", move(dom_args)));
        auto pre1 = make_unique<FuncCall>("not_in", move(pre1_args));

        vector<unique_ptr<Expr>> args1;
        args1.push_back(make_unique<Var>("username"));
        args1.push_back(make_unique<Var>("password"));
        auto call1 = make_unique<APIcall>(make_unique<FuncCall>("register_user", move(args1)),
                                          Response(HTTPResponseCode::CREATED_201, nullptr));

        vector<unique_ptr<Expr>> post1_args, index_args;
        index_args.push_back(make_unique<Var>("U"));
        index_args.push_back(make_unique<Var>("username"));
        post1_args.push_back(make_unique<FuncCall>("[]", move(index_args)));
        post1_args.push_back(make_unique<Var>("password"));
        auto post1 = make_unique<FuncCall>("=", move(post1_args));

        apis.push_back(make_unique<API>(move(pre1), move(call1), Response(HTTPResponseCode::CREATED_201, move(post1))));

        // -------- AuthenticateOK --------
        vector<unique_ptr<Expr>> pre2_args, index2_args;
        index2_args.push_back(make_unique<Var>("U"));
        index2_args.push_back(make_unique<Var>("username"));
        pre2_args.push_back(make_unique<FuncCall>("[]", move(index2_args)));
        pre2_args.push_back(make_unique<Var>("password"));
        auto pre2 = make_unique<FuncCall>("=", move(pre2_args));

        vector<unique_ptr<Expr>> args2;
        args2.push_back(make_unique<Var>("username"));
        args2.push_back(make_unique<Var>("password"));
        auto call2 = make_unique<APIcall>(make_unique<FuncCall>("authenticate", move(args2)),
                                          Response(HTTPResponseCode::OK_200, nullptr));

        vector<unique_ptr<Expr>> post2_args, post2_index;
        post2_index.push_back(make_unique<Var>("token"));
        post2_index.push_back(make_unique<Var>("username"));
        post2_args.push_back(make_unique<FuncCall>("[]", move(post2_index)));
        post2_args.push_back(make_unique<Var>("tokenVal"));
        auto post2 = make_unique<FuncCall>("=", move(post2_args));

        apis.push_back(make_unique<API>(move(pre2), move(call2), Response(HTTPResponseCode::OK_200, move(post2))));

        // -------- GetMenuOK(CanteenY) --------
        vector<unique_ptr<Expr>> args3;
        args3.push_back(make_unique<Var>("CanteenY"));
        auto call3 = make_unique<APIcall>(make_unique<FuncCall>("get_menu", move(args3)),
                                          Response(HTTPResponseCode::OK_200, nullptr));

        vector<unique_ptr<Expr>> post3_args;
        post3_args.push_back(make_unique<Var>("MenuY"));
        vector<unique_ptr<Expr>> index3_args;
        index3_args.push_back(make_unique<Var>("MenuMap"));
        index3_args.push_back(make_unique<Var>("CanteenY"));
        post3_args.push_back(make_unique<FuncCall>("[]", move(index3_args)));
        auto post3 = make_unique<FuncCall>("=", move(post3_args));

        apis.push_back(make_unique<API>(nullptr, move(call3), Response(HTTPResponseCode::OK_200, move(post3))));

        // -------- AddToCartOK(ItemY) --------
        vector<unique_ptr<Expr>> pre4_args;
        pre4_args.push_back(make_unique<Var>("ItemY"));
        pre4_args.push_back(make_unique<Var>("MenuY"));
        auto pre4 = make_unique<FuncCall>("in", move(pre4_args));

        vector<unique_ptr<Expr>> args4;
        args4.push_back(make_unique<Var>("ItemY"));
        auto call4 = make_unique<APIcall>(make_unique<FuncCall>("add_to_cart", move(args4)),
                                          Response(HTTPResponseCode::OK_200, nullptr));

        vector<unique_ptr<Expr>> post4_args;
        post4_args.push_back(make_unique<Var>("cart"));
        post4_args.push_back(make_unique<Var>("ItemY"));
        auto post4 = make_unique<FuncCall>("add_to_set", move(post4_args));

        apis.push_back(make_unique<API>(move(pre4), move(call4), Response(HTTPResponseCode::OK_200, move(post4))));

        // -------- PlaceOrderOK --------
        vector<unique_ptr<Expr>> pre5_args;
        pre5_args.push_back(make_unique<Var>("cart"));
        pre5_args.push_back(make_unique<FuncCall>("empty_set", vector<unique_ptr<Expr>>{}));
        auto pre5 = make_unique<FuncCall>("!=", move(pre5_args));

        auto call5 = make_unique<APIcall>(make_unique<FuncCall>("place_order", vector<unique_ptr<Expr>>{}),
                                          Response(HTTPResponseCode::CREATED_201, nullptr));

        vector<unique_ptr<Expr>> post5_args;
        post5_args.push_back(make_unique<Var>("cart"));
        auto post5 = make_unique<FuncCall>("clear", move(post5_args));

        apis.push_back(make_unique<API>(move(pre5), move(call5), Response(HTTPResponseCode::CREATED_201, move(post5))));

        // -------- Symbol Table --------
        SymbolTable *sym3 = new SymbolTable();
        sym3->symtable.insert(Var("username"));
        sym3->symtable.insert(Var("password"));
        sym3->symtable.insert(Var("tokenVal"));
        sym3->symtable.insert(Var("CanteenY"));
        sym3->symtable.insert(Var("MenuMap"));
        sym3->symtable.insert(Var("MenuY"));
        sym3->symtable.insert(Var("ItemY"));
        sym3->symtable.insert(Var("cart"));
        root.children.push_back(sym3);
    }
};
