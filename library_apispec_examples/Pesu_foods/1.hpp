#include <iostream>
#include <memory>
#include <vector>
#include "../../ast.hpp"
#include "../../algo.hpp"

using namespace std;

class foodapp_flow {
public:
    static void build(vector<unique_ptr<API>> &apis, SymbolTable &root) {
        // -------- Step 1: RegisterUserOK --------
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

        // -------- Step 2: AuthenticateOK --------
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

        // -------- Step 3: AddToCartOK(ItemFromCanteenX) --------
        vector<unique_ptr<Expr>> pre3_args;
        pre3_args.push_back(make_unique<Var>("ItemFromCanteenX"));
        pre3_args.push_back(make_unique<Var>("MenuList"));
        auto pre3 = make_unique<FuncCall>("in", move(pre3_args));

        vector<unique_ptr<Expr>> args3;
        args3.push_back(make_unique<Var>("ItemFromCanteenX"));
        auto call3 = make_unique<APIcall>(make_unique<FuncCall>("add_to_cart", move(args3)),
                                          Response(HTTPResponseCode::OK_200, nullptr));

        vector<unique_ptr<Expr>> post3_args;
        post3_args.push_back(make_unique<Var>("cart"));
        post3_args.push_back(make_unique<Var>("ItemFromCanteenX"));
        auto post3 = make_unique<FuncCall>("add_to_set", move(post3_args));

        apis.push_back(make_unique<API>(move(pre3), move(call3), Response(HTTPResponseCode::OK_200, move(post3))));

        // -------- Step 4: PlaceOrderOK(Order1) --------
        vector<unique_ptr<Expr>> pre4_args;
        pre4_args.push_back(make_unique<Var>("cart"));
        auto pre4 = make_unique<FuncCall>("not_empty", move(pre4_args));

        vector<unique_ptr<Expr>> args4;
        args4.push_back(make_unique<Var>("Order1"));
        auto call4 = make_unique<APIcall>(make_unique<FuncCall>("place_order", move(args4)),
                                          Response(HTTPResponseCode::CREATED_201, nullptr));

        vector<unique_ptr<Expr>> post4_args, post4_index;
        post4_index.push_back(make_unique<Var>("orders"));
        post4_index.push_back(make_unique<Var>("Order1"));
        post4_args.push_back(make_unique<FuncCall>("[]", move(post4_index)));
        post4_args.push_back(make_unique<Var>("cart"));
        auto post4 = make_unique<FuncCall>("=", move(post4_args));

        apis.push_back(make_unique<API>(move(pre4), move(call4), Response(HTTPResponseCode::CREATED_201, move(post4))));

        // -------- Symbol Table --------
        SymbolTable *sym2 = new SymbolTable();
        sym2->symtable.insert(Var("username"));
        sym2->symtable.insert(Var("password"));
        sym2->symtable.insert(Var("tokenVal"));
        sym2->symtable.insert(Var("ItemFromCanteenX"));
        sym2->symtable.insert(Var("MenuList"));
        sym2->symtable.insert(Var("Order1"));
        root.children.push_back(sym2);
    }
};
