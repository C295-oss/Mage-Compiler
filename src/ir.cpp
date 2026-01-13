#include <cassert>
#include <cstdio>
#include <llvm/ADT/APFloat.h>
#include <llvm/ADT/StringRef.h>
#include <llvm/Analysis/LoopAnalysisManager.h>
#include <llvm/Config/llvm-config.h>
#include <llvm/IR/Constant.h>
#include <llvm/IR/Constants.h>
#include <llvm/IR/DerivedTypes.h>
#include <llvm/IR/Function.h>
#include <llvm/IR/Instructions.h>
#include <llvm/IR/Type.h>
#include <llvm/IR/Value.h>
#include <llvm/IR/Verifier.h>
#include <llvm/Passes/PassBuilder.h>
#include <llvm/Support/Error.h>
#include <llvm/IR/BasicBlock.h>
#include <llvm/Support/raw_ostream.h>
#include <llvm/Transforms/InstCombine/InstCombine.h>
#include <llvm/Transforms/Scalar/LoopPassManager.h>
#include <llvm/Transforms/Scalar/SimplifyCFG.h>
#include <llvm/Transforms/Scalar/Reassociate.h>
#include <llvm/Transforms/Scalar/ConstantHoisting.h>
#include <llvm/Transforms/Scalar/GVN.h>
#include <llvm/Support/TargetSelect.h>
#include <llvm/MC/TargetRegistry.h>
#include <llvm/Target/TargetMachine.h>
#include <llvm/Target/TargetOptions.h>
#include <llvm/TargetParser/Host.h>
#include <llvm/Support/FileSystem.h>
#include <llvm/IR/LegacyPassManager.h>

#include <memory>
#include <string.h>

#include "ir.hpp"
#include "ast.h"

using namespace llvm;

static int num_tabs = 0;

// CodeGen for Expressions

Value* codegen_expr(expr_node* expr);


Value* codegen_void(expr_node* expr)
{
    return nullptr;
}


Value* codegen_int(expr_node* expr)
{
    // TODO: Did the really quick solution of converting everything to a double
    
    return ConstantFP::get(
        *TheContext,
        APFloat(expr->data.int_val + 0.0)
    );
}


Value* codegen_double(expr_node* expr)
{
    return ConstantFP::get(
        *TheContext,
        APFloat(expr->data.double_val)
    );
}

Value* codegen_str(expr_node* expr)
{
    return Builder->CreateGlobalString(expr->data.string_val);
}


Value* codegen_unop(expr_node* expr)
{
    Value* val = codegen_expr(expr->data.un_ops.val);

    switch(expr->data.un_ops.op)
    {
        case not_op:
            return Builder->CreateNot(val);
        case neg_op:
            return Builder->CreateFNeg(val);
        default:
            assert(false);
    }
}


Value* codegen_binop(expr_node* expr)
{
    printf("codegen_binop\n");

    Value* lhs_val = codegen_expr(expr->data.bin_ops.lhs);
    
    printf("codegen_binop: got first value\n");
    Value* rhs_val = codegen_expr(expr->data.bin_ops.rhs);

    printf("codegen_binop: got second value\n");

    switch(expr->data.bin_ops.op)
    {
        case add_op:
            return Builder->CreateFAdd(lhs_val, rhs_val);
        case sub_op:
            return Builder->CreateFSub(lhs_val, rhs_val);
        case mul_op:
            return Builder->CreateFMul(lhs_val, rhs_val);
        case div_op:
            return Builder->CreateFDiv(lhs_val, rhs_val);
        case mod_op:
            return Builder->CreateSRem(lhs_val, rhs_val, "modtmp");
        case xor_op:
            return Builder->CreateXor(lhs_val, rhs_val);
        case eq_op:
            return Builder->CreateFCmpUEQ(lhs_val, rhs_val);
        case ne_op:
            return Builder->CreateFCmpUNE(lhs_val, rhs_val);
        case gt_op:
            return Builder->CreateFCmpUGT(lhs_val, rhs_val);
        case lt_op:
            return Builder->CreateFCmpULT(lhs_val, rhs_val);
        case le_op:
            return Builder->CreateFCmpULE(lhs_val, rhs_val);

        default:
            assert(false);
    }
}


Value* codegen_name(expr_node* expr)
{
    assert(false);
}


Value* codegen_funcall(expr_node* expr)
{
    assert(false);
}


Value* codegen_expr(expr_node* expr)
{
    printf("codegen_expr\n");
    
    switch(expr->kind)
    {
        case expr_node::int_expr:
            printf("codegen_int\n");
            return codegen_int(expr);
		case expr_node::double_expr:
            printf("codegen_double\n");
            return codegen_double(expr);
		case expr_node::unop_expr:
            printf("codegen_unop\n");
            return codegen_unop(expr);
		case expr_node::binop_expr:
            printf("codegen_binop\n");
            return codegen_binop(expr);
		case expr_node::str_expr:
            printf("codegen_str\n");
            return codegen_str(expr);
		case expr_node::name_expr:
            printf("codegen_name\n");
            return codegen_name(expr);
		case expr_node::void_expr:
            printf("codegen_void\n");
            return codegen_void(expr);
		case expr_node::function_call_expr:
            return codegen_funcall(expr);
        default:
            assert(false);
    }
}


// CodeGen for Statements


void codegen_stmts(list* stmts);
void codegen_stmt(stmt_node* stmt);


Value* codegen_return(stmt_node* stmt)
{
    // ReturnInst* ret = Builder->CreateRet(val);
    // TODO: Check if in a function or not. If in a function return multiple
    // types. If not, then only return int.

    // Value* val = codegen_expr(stmt->data.print_expr_stmt);

    assert(false);
}


void codegen_if(stmt_node* stmt)
{
    printf("codegen_if\n");
    
    Value* cond = codegen_expr(stmt->data.if_stmt.cond);
    
    // Ex: if (1)
    if (cond->getType()->isIntegerTy())
    { 
        cond = Builder->CreateFCmpONE(
            cond,
            ConstantFP::get(*TheContext, APFloat(0.0)), 
            "if_stmt"
        );
    }

    // Setup block
    Function* if_func = Builder->GetInsertBlock()->getParent();

    // Create basic blocks for merge and then
    BasicBlock* thenBB = BasicBlock::Create(*TheContext, "ifstmt", if_func);
    BasicBlock* mergeBB = BasicBlock::Create(*TheContext, "ifstmt");
    
    // Creating the branch. If the condion is false, go straight to merge
    BranchInst* cond_branch = Builder->CreateCondBr(cond, thenBB, mergeBB);

    Builder->SetInsertPoint(thenBB);
    codegen_stmts(stmt->data.if_stmt.block);

    if (!Builder->GetInsertBlock()->getTerminator())
    {
        Builder->CreateBr(mergeBB);
    }
        
    // Every block must end with a branch
    // We branch the merge to exit the if statement.
    Builder->CreateBr(mergeBB);

    // End has been reached. Setting the block up
    // so the rest of the program can continue.
    if_func->insert(if_func->end(), mergeBB);
    Builder->SetInsertPoint(mergeBB);
}


void codegen_while(stmt_node* stmt)
{
    Value* cond = codegen_expr(stmt->data.while_stmt.cond);
    Function* while_func = Builder->GetInsertBlock()->getParent();


    BasicBlock* pre_whileBB  = BasicBlock::Create(*TheContext);
    BasicBlock* while_loopBB = BasicBlock::Create(*TheContext);
    BasicBlock* post_whileBB = BasicBlock::Create(*TheContext);


    Builder->CreateBr(pre_whileBB);
    Builder->SetInsertPoint(pre_whileBB);

    Value* condV = Builder->CreateFCmpONE(
      cond,
      ConstantFP::get(*TheContext, APFloat(0.0)), 
      "while_stmt");


    Builder->CreateCondBr(
        condV,
        while_loopBB, 
        post_whileBB
    );


    Builder->CreateBr(while_loopBB);
    Builder->SetInsertPoint(while_loopBB);
    codegen_stmts(stmt->data.while_stmt.block);


    Builder->CreateBr(post_whileBB);

    // End has been reached. Setting the block up
    // so the rest of the program can continue.
    while_func->insert(while_func->end(), post_whileBB);
    Builder->SetInsertPoint(post_whileBB);
}


void codegen_do_while(stmt_node* stmt)
{
    Value* end_val = codegen_expr(stmt->data.loop_stmt.cond);

    Function* do_func = Builder->GetInsertBlock()->getParent();
    BasicBlock* do_bodyBB = BasicBlock::Create(*TheContext, "do_while_stmt", do_func);
    BasicBlock* do_condBB  = BasicBlock::Create(*TheContext, "do_while_stmt", do_func);
    BasicBlock* post_doBB = BasicBlock::Create(*TheContext, "do_while_stmt", do_func);

    Builder->CreateBr(do_bodyBB);
    Builder->SetInsertPoint(do_bodyBB);
    codegen_stmts(stmt->data.do_while_stmt.block);


    Builder->CreateBr(do_condBB);
    Builder->SetInsertPoint(do_condBB);


    Value* cond = Builder->CreateFCmpONE(
        end_val,
        ConstantFP::get(*TheContext, APFloat(0.0)), 
        "do_while_stmt"
    );

    Builder->CreateCondBr(
        cond, 
        do_bodyBB, 
        post_doBB
    );


    Builder->CreateBr(post_doBB);

    // End has been reached. Setting the block up
    // so the rest of the program can continue.
    do_func->insert(do_func->end(), post_doBB);
    Builder->SetInsertPoint(post_doBB);
}


void codegen_loop(stmt_node* stmt)
{
    Value* end_val = codegen_expr(stmt->data.loop_stmt.cond);
    

    AllocaInst* Alloca = Builder->CreateAlloca(Type::getFloatTy(*TheContext), nullptr, "loop_stmt");
    Builder->CreateStore(ConstantFP::get(*TheContext, APFloat(0.0)), Alloca);


    // Setup block
    Function* loop_func = Builder->GetInsertBlock()->getParent();

    BasicBlock* pre_loopBB  = BasicBlock::Create(*TheContext, "loop_stmt");
    BasicBlock* loop_bodyBB = BasicBlock::Create(*TheContext, "loop_stmt", loop_func);
    BasicBlock* post_LoopBB = BasicBlock::Create(*TheContext, "loop_stmt");

    
    // Check if the current loop val matches the end_val
    Builder->CreateBr(pre_loopBB);
    Builder->SetInsertPoint(pre_loopBB);

    Value* cond = Builder->CreateFCmpONE(
        end_val,
        Builder->CreateLoad(Type::getFloatTy(*TheContext), Alloca, "loop_stmt")
    );
    Builder->CreateCondBr(cond, post_LoopBB, loop_bodyBB);


    // Create an unconditional 'br label X' instruction.
    // Falls through to the loop statements
    Builder->CreateBr(loop_bodyBB);
    // This specifies that created instructions should be appended to the end of the specified block.
    Builder->SetInsertPoint(loop_bodyBB);
    codegen_stmts(stmt->data.loop_stmt.block);


    // Increment the loop counter
    Value* step_val = ConstantFP::get(*TheContext, APFloat(1.0));
    Value* curr_val = Builder->CreateLoad(Type::getFloatTy(*TheContext), Alloca, "loop_stmt");
    Value* next_val = Builder->CreateFAdd(curr_val, step_val, "loop_stmt");
    Builder->CreateStore(next_val, Alloca);
    
    // Jumping back to checking the loop counter post-increment
    Builder->CreateBr(pre_loopBB);


    // End has been reached. Setting the block up
    // so the rest of the program can continue.
    loop_func->insert(loop_func->end(), post_LoopBB);
    Builder->SetInsertPoint(post_LoopBB);
}


void codegen_loc_var_declare(stmt_node* stmt)
{
    assert("codegen_loc_var_declare: TODO");
}


void codegen_assign(stmt_node* stmt)
{
    assert("codegen_assign: TODO");
}


void codegen_funcall(stmt_node* stmt)
{
    assert("codegen_funcall: TODO");
}


void codegen_print(stmt_node* stmt)
{    
    Value* print_val = codegen_expr(stmt->data.print_expr_stmt);
    
    auto ptr = PointerType::get(*TheContext, 0);

    const auto printf_type = FunctionType::get(Type::getInt32Ty(*TheContext), {ptr}, true);
    // creating a symbolic reference.
    FunctionCallee printf_function = TheModule->getOrInsertFunction("printf", printf_type);

    // LLVM is incomplete by design, and it relies on the linked to find the machine
    // code for printf in the C libc when the compiled program is ran.

    // Variadic: printf is a variadic function (it takes a variable number of args). 

    Function* print_func = Builder->GetInsertBlock()->getParent();
    
    Builder->CreateCall(printf_function, {print_val});
}


void codegen_stmts(list* lst)
{
    if (lst == NULL) { return; }

    list* temp = lst;
    while (temp != NULL)
    {
        if (lst == NULL) { break; }
        
        codegen_stmt((stmt_node* ) temp->value);
        temp = temp->next;
    }
}


void codegen_stmt(stmt_node* stmt)
{
    if (stmt == NULL) { return; }

    switch(stmt->kind)
    {
        case stmt_node::print_stmt:
            codegen_print(stmt);
            break;
        case stmt_node::return_stmt:
            codegen_return(stmt);
            break;
        case stmt_node::if_stmt:
            codegen_if(stmt);
            break;
        case stmt_node::while_stmt:
            codegen_while(stmt);
            break;
        case stmt_node::do_while_stmt:
            codegen_do_while(stmt);
            break;
        case stmt_node::loop_stmt:
            codegen_loop(stmt);
            break;
        case stmt_node::loc_var_declare_stmt:
            codegen_loc_var_declare(stmt);
            break;
        case stmt_node::assign_stmt:
            codegen_assign(stmt);
            break;
        case stmt_node::fun_call_stmt:
            codegen_funcall(stmt);
            break;

        default:
            assert("codegen_stmt: switch case doesn't cover everything");
    }
}


// General CodeGen


void init_codegen(const std::string &moduleName)
{
    TheContext = std::make_unique<LLVMContext>();
    TheModule = std::make_unique<Module>(moduleName, *TheContext);
    Builder = std::make_unique<IRBuilder<>>(*TheContext);
}


void llvm_optimizaitons(llvm::Function& MainFunc)
{
    // LLVM supports per-function passes

    // The FunctionPassManager holds and organizes the LLVM optimizations
    std::unique_ptr<FunctionPassManager> FPM  = std::make_unique<FunctionPassManager>();

    
    // The AnalysisManagers allow us to add passes 
    FunctionAnalysisManager FAM = FunctionAnalysisManager();
    LoopAnalysisManager LAM = LoopAnalysisManager();
    CGSCCAnalysisManager CGAM = CGSCCAnalysisManager();
    ModuleAnalysisManager MAM = ModuleAnalysisManager();
    PassInstrumentationCallbacks PIC = PassInstrumentationCallbacks();
    StandardInstrumentations SI = StandardInstrumentations(*TheContext, true);
    SI.registerCallbacks(PIC, &MAM);
    
    // Register the analysis passes used by the transformation passes
    PassBuilder PB;
    PB.registerModuleAnalyses(MAM);
    PB.registerLoopAnalyses(LAM);
    PB.registerCGSCCAnalyses(CGAM);
    PB.registerFunctionAnalyses(FAM);
    PB.crossRegisterProxies(LAM, FAM, CGAM, MAM);


    // Simple peephole optimizations
    FPM->addPass(InstCombinePass());
    
    // Reassociate exprs
    FPM->addPass(ReassociatePass());
    
    
    // Does the following
    // Common Sub-expression elimination:
    //      Identifying expressions that are computationally equivalent to a
    //      constant value and replacing them with one. Assigns a unique number to
    //      each expression in a program and then replacing exprs with the same value
    //      with a single val.
    // Global constant propagation
    //      Replaces values that always have the same value with that
    //      value.
    FPM->addPass(GVNPass());

    // Creates cononical IR. Bypass transformations that are
    // likely to improve performance but make analysis for other passes
    // more difficult
    FPM->addPass(SimplifyCFGPass());
    

    FPM->run(MainFunc, FAM);
}


void ast_to_ir(program *p, std::string exe_name)
{
    init_codegen("Mage");

    // specify architecture to target
    // target triple: <arch><sub>-<vendor>-<sys>-<abi>
    auto TargetTriple = sys::getDefaultTargetTriple();

    InitializeAllTargetInfos();
    InitializeAllTargets();
    InitializeAllTargetMCs();
    InitializeAllAsmParsers();
    InitializeAllAsmPrinters();


    std::string Error;
    auto Target = TargetRegistry::lookupTarget(TargetTriple, Error);

    // Print an error and exit if we couldn't find the requested target.
    // This generally occurs if we've forgotten to initialise the
    // TargetRegistry or we have a bogus target triple.
    if (!Target) 
    {
        assert(0 == 1);
    }

    auto CPU = "generic";
    auto Features = "";

    TargetOptions opt;
    auto TargetMachine = Target->createTargetMachine(TargetTriple, CPU, Features, opt, Reloc::PIC_);


    // defining target and data layout. Not necessary,
    //      but a recommended as opimizations benefit from knowing 
    //      the target and data layout
    // TheModule->setDataLayout(TargetMachine->createDataLayout());
    // llvm::Triple triple(TargetTriple); // Convert string to triple object
    // TheModule->setTargetTriple(triple);
    

    // Create main
    FunctionType *FT = FunctionType::get(Type::getInt32Ty(*TheContext), false);
    Function *MainFunc = Function::Create(FT, Function::ExternalLinkage, "main", TheModule.get());

    // Create the entry basic block and tell the builder to start there
    BasicBlock *BB = BasicBlock::Create(*TheContext, "entry", MainFunc);
    Builder->SetInsertPoint(BB);
    
    // codegen_funcs(p->functions);
    codegen_stmts(p->program_block);

    // Adding default return so block is valid
    Builder->CreateRet(ConstantInt::get(*TheContext, APInt(32, 0)));


    // Run optimizations
    printf("Running built-in LLVM optimizations.\n\n");
    llvm_optimizaitons(*MainFunc);


    // Print all of the generated code -- done for debugging.
    // printf("IR built. printing out: \n\n");
    // TheModule->print(errs(), nullptr);


    printf("Defining file to write to.\n\n");
    // defining where we write a file to
    auto Filename = exe_name;
    std::error_code EC;
    raw_fd_ostream dest(Filename, EC, sys::fs::OpenFlags::OF_None);

    if (EC) 
    {
        printf("Could not open file: %s\n\n", exe_name.c_str());
        assert(0 == 1);
    }


    // Pass that emits object code
    printf("Pass that emits object code.\n\n");
    legacy::PassManager pass;
    auto FileType = CodeGenFileType::ObjectFile;

    if (TargetMachine->addPassesToEmitFile(pass, dest, nullptr, FileType))
    {

        printf("TargetMachine can't emit a file of this type");
        assert(0 == 1);
    }
    pass.run(*TheModule);
    dest.flush();
}
