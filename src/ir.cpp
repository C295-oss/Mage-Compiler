#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <string>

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
#include <llvm/IR/Module.h>
#include <llvm/IRReader/IRReader.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/Support/SourceMgr.h>
#include <llvm/Support/FileSystem.h>
#include "llvm/Support/VirtualFileSystem.h"

#include "ir.hpp"
#include "ast.h"

using namespace llvm;

static int num_tabs = 0;


bool linkWithSystemCall(const std::string& objFile, const std::string& outFile) 
{
    std::string cmd = "clang " + objFile + " -o " + outFile;
    int result = system(cmd.c_str());
    return result == 0;
}


// CodeGen for Expressions

static AllocaInst* CreateEntryBlockAlloca(Function* TheFunction, const std::string& VarName, Type* VarType = nullptr) 
{
    // If no type is specified, default to double for now
    if (!VarType) {
        VarType = Type::getDoubleTy(*TheContext);
    }
    
    IRBuilder<> TmpBuilder(&TheFunction->getEntryBlock(), TheFunction->getEntryBlock().begin());
    return TmpBuilder.CreateAlloca(VarType, nullptr, VarName);
}


Value* codegen_expr(expr_node* expr);


Value* codegen_void(expr_node* expr)
{
    return nullptr;
}


Value* codegen_int(expr_node* expr)
{
    return ConstantFP::get(
        *TheContext,
        APFloat((double)expr->data.int_val)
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
    #ifdef DEBUG
        fprintf(stdout, "codegen_binop\n");
    #endif

    Value* lhs_val = codegen_expr(expr->data.bin_ops.lhs);
    
    #ifdef DEBUG
        fprintf(stdout, "codegen_binop: got first value\n");
    #endif
    
    Value* rhs_val = codegen_expr(expr->data.bin_ops.rhs);

    #ifdef DEBUG
        fprintf(stdout, "codegen_binop: got second value\n");
    #endif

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
    #ifdef DEBUG
        printf("codegen_name\n");
    #endif

    // Look up the address
    Value* val = NamedValues[expr->data.string_val];
    if (!val) { 
        fprintf(stderr, "Error: Unknown variable name '%s'\n", expr->data.string_val);
        return nullptr; 
    }

    AllocaInst* Alloca = dyn_cast<AllocaInst>(Alloca);
    assert(Alloca && "Stored variable in symbol table is not an AllocaInst!");

    // Load the value out of the stack slot
    return Builder->CreateLoad(Alloca->getAllocatedType(), Alloca, expr->data.string_val);
}


Value* codegen_funcall(expr_node* expr)
{
    assert(false);
}


Value* codegen_expr(expr_node* expr)
{
    #ifdef DEBUG
        fprintf(stdout, "codegen_expr\n");
    #endif

    switch(expr->kind)
    {
        case expr_node::int_expr:
            fprintf(stdout, "codegen_int\n");
            return codegen_int(expr);
		case expr_node::double_expr:
            fprintf(stdout, "codegen_double\n");
            return codegen_double(expr);
		case expr_node::unop_expr:
            fprintf(stdout, "codegen_unop\n");
            return codegen_unop(expr);
		case expr_node::binop_expr:
            fprintf(stdout, "codegen_binop\n");
            return codegen_binop(expr);
		case expr_node::str_expr:
            fprintf(stdout, "codegen_str\n");
            return codegen_str(expr);
		case expr_node::name_expr:
            fprintf(stdout, "codegen_name\n");
            return codegen_name(expr);
		case expr_node::void_expr:
            fprintf(stdout, "codegen_void\n");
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
    #if DEBUG
        fprintf(stdout, "codegen_if\n");
    #endif
    
    Value* cond = codegen_expr(stmt->data.if_stmt.cond);
    cond = Builder->CreateFCmpONE(cond, ConstantFP::get(*TheContext, APFloat(0.0)), "ifcond");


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
    

    // End has been reached. Setting the block up
    // so the rest of the program can continue.
    if_func->insert(if_func->end(), mergeBB);
    Builder->SetInsertPoint(mergeBB);
}


void codegen_while(stmt_node* stmt)
{
    #if DEBUG
        fprintf(stdout, "codegen_while\n");
    #endif 

    Function *TheFunc = Builder->GetInsertBlock()->getParent();
    

    BasicBlock* cond_bb  = BasicBlock::Create(*TheContext, "while_cond", TheFunc);
    BasicBlock* body_bb  = BasicBlock::Create(*TheContext, "while_body", TheFunc);
    BasicBlock* after_bb = BasicBlock::Create(*TheContext, "while_end",  TheFunc);

    // Go to the first block which handles the condition.
    // Tell the builder to insert instructions in that block
    Builder->CreateBr(cond_bb);
    Builder->SetInsertPoint(cond_bb);
    Value* cond_val = codegen_expr(stmt->data.loop_stmt.cond);
    if(!cond_val) {return;}

    Value* cond_check = Builder->CreateFCmpONE(
        cond_val, ConstantFP::get(*TheContext, APFloat(0.0)), "while_stmt"
    );

    // Create a branch that either goes to the end or into the body.
    Builder->CreateCondBr(cond_check, body_bb, after_bb);
    Builder->SetInsertPoint(body_bb);

    codegen_stmts(stmt->data.loop_stmt.block);

    // If the loop body doesn't want to terminate yet 'return' or 'break'.
    // Branch back to the condition
    if(!Builder->GetInsertBlock()->getTerminator())
    {
        Builder->CreateBr(cond_bb);
    }
    
    // Set insert point after so the program can continue
    Builder->SetInsertPoint(after_bb);
}


void codegen_do_while(stmt_node* stmt)
{
    #if DEBUG
        fprintf(stdout, "codegen_do_while\n");
    #endif

    // LLVM IR is SSA, so end_val was generated in whatever block was active before the loop started.
    // the condition needs to be evaluated after the body runs. 

    Function* do_func = Builder->GetInsertBlock()->getParent();
    BasicBlock* do_bodyBB = BasicBlock::Create(*TheContext, "do_while_stmt", do_func);
    BasicBlock* do_condBB  = BasicBlock::Create(*TheContext, "do_while_stmt", do_func);
    BasicBlock* post_doBB = BasicBlock::Create(*TheContext, "do_while_stmt", do_func);

    Builder->CreateBr(do_bodyBB);
    Builder->SetInsertPoint(do_bodyBB);
    codegen_stmts(stmt->data.do_while_stmt.block);
    Builder->CreateBr(do_condBB);


    Builder->SetInsertPoint(do_condBB);
    Value* end_val = codegen_expr(stmt->data.loop_stmt.cond);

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

    // End has been reached. Setting the block up
    // so the rest of the program can continue.
    Builder->SetInsertPoint(post_doBB);
}


void codegen_loop(stmt_node* stmt)
{
    #ifdef DEBUG
        fprintf(stdout, "codegen_loop\n");
    #endif

    Value* start_val = ConstantFP::get(*TheContext, APFloat(0.0)); 

    Function *TheFunc = Builder->GetInsertBlock()->getParent();
    
    BasicBlock* pre_header_bb = Builder->GetInsertBlock();
    BasicBlock* body_bb       = BasicBlock::Create(
        *TheContext,
        "loop_stmt",
        TheFunc
    );

    // Fall straight into the loop body
    Builder->CreateBr(body_bb);
    Builder->SetInsertPoint(body_bb);

    PHINode* variable = Builder->CreatePHI(Type::getDoubleTy(*TheContext), 2);
    variable->addIncoming(start_val, pre_header_bb);
    // Value* old_val = start_val;

    codegen_stmts(stmt->data.loop_stmt.block);


    Value* step_val = ConstantFP::get(*TheContext, APFloat(1.0));
    Value* next_val = Builder->CreateFAdd(variable, step_val, "loop_stmt");

    // check end condition
    // Comparing to stepped value. If it is true, jump to end. if false, jump back to body.
    
    Value* end_val = codegen_expr(stmt->data.loop_stmt.cond);
    end_val= Builder->CreateFCmpONE(next_val, end_val, "loop_stmt");    

    BasicBlock *post_loop_bb = Builder->GetInsertBlock();
    BasicBlock *after_bb = BasicBlock::Create(*TheContext, "afterloop", TheFunc);
    
    // conditional branch at end of post_loop_bb
    Builder->CreateCondBr(end_val, body_bb, after_bb);
    variable->addIncoming(next_val, post_loop_bb);
    Builder->SetInsertPoint(after_bb);
}


Value* codegen_loc_var_declare(stmt_node* stmt)
{
    #ifdef DEBUG
        fprintf(stdout, "codegen_codegen_loc_var_declare\n");
    #endif

    Function* TheFunction = Builder->GetInsertBlock()->getParent();

    Value* InitVal = codegen_expr(stmt->data.loc_var_declare_stmt.val);
    if (!InitVal) { return nullptr; }

    // Create the alloca on the stack
    AllocaInst* Alloca = CreateEntryBlockAlloca(TheFunction, stmt->data.loc_var_declare_stmt.name, InitVal->getType());

    // Store the initial value
    Builder->CreateStore(InitVal, Alloca);

    // Save the stack pointer in our symbol table
    NamedValues[stmt->data.loc_var_declare_stmt.name] = Alloca;

    return InitVal;
}


void codegen_assign(stmt_node* stmt)
{
    #ifdef DEBUG
        fprintf(stdout, "codegen_assign\n");
    #endif

    // 1. Find the stack slot for this variable
    Value* val = NamedValues[stmt->data.assign_stmt.name];
    if (!val) {
        fprintf(stderr, "Error: Unknown variable name '%s'\n", stmt->data.assign_stmt.name);
        return;
    }

    AllocaInst* Alloca = dyn_cast<AllocaInst>(val);
    assert(Alloca && "Stored variable in symbol table is not an AllocaInst!");

    // 2. Evaluate the new expression
    Value* Val = codegen_expr(stmt->data.assign_stmt.val);

    // 3. Store the new value in the stack slot
    Builder->CreateStore(Val, Alloca);
}


void codegen_funcall(stmt_node* stmt)
{
    assert("codegen_funcall: TODO");
}


void codegen_print(stmt_node* stmt)
{   
    #ifdef DEBUG
        fprintf(stdout, "codegen_print\n");
    #endif
    


    // Create a function
    llvm::FunctionType *funcType = llvm::FunctionType::get(llvm::Type::getInt32Ty(*TheContext), false);
    llvm::Function *mainFunc = llvm::Function::Create(funcType, llvm::Function::ExternalLinkage, "main", &*TheModule);

    // Create basic block
    llvm::BasicBlock *entry = llvm::BasicBlock::Create(*TheContext, "entry", mainFunc);
    Builder->SetInsertPoint(entry);

    // Create the string constant and get i8* pointer directly
    llvm::Value *helloStr = Builder->CreateGlobalStringPtr("Hello World\n");

    // Declare puts
    llvm::Function *putsFunc = TheModule->getFunction("puts");
    if (!putsFunc) {
        llvm::FunctionType *putsType = llvm::FunctionType::get(llvm::Type::getInt32Ty(*TheContext), {llvm::Type::getInt16Ty(*TheContext)}, false);
        putsFunc = llvm::Function::Create(putsType, llvm::Function::ExternalLinkage, "puts", &*TheModule);
    }

    // Call puts
    Builder->CreateCall(putsFunc, {helloStr});
}


void codegen_stmts(list* lst)
{
    #ifdef DEBUG
        fprintf(stdout, "codegen_stmts\n");
    #endif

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
    #ifdef DEBUG
        fprintf(stdout, "codegen_stmt\n");
    #endif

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
    #ifdef DEBUG
        fprintf(stdout, "init_codegen\n");
    #endif

    TheContext = std::make_unique<LLVMContext>();
    TheModule = std::make_unique<Module>(moduleName, *TheContext);
    Builder = std::make_unique<IRBuilder<>>(*TheContext);
}


void llvm_optimizaitons(llvm::Function& MainFunc)
{
    #ifdef DEBUG
        fprintf(stdout, "llvm_optimizations\n");
    #endif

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


void ast_to_ir(program *p, char* name)
{
    std::string exe_name;
    exe_name = name;

    #ifdef DEBUG
        fprintf(stdout, "ast_to_ir\n");
    #endif

    init_codegen("Mage");

    #ifdef DEBUG
        fprintf(stdout, "init_codegen finished\n");
    #endif

    // specify architecture to target
    // target triple: <arch><sub>-<vendor>-<sys>-<abi>
    std::string tripleStr = llvm::sys::getDefaultTargetTriple();

    InitializeAllTargetInfos();
    InitializeAllTargets();
    InitializeAllTargetMCs();
    InitializeAllAsmParsers();
    InitializeAllAsmPrinters();


    std::string Error;
    auto Target = TargetRegistry::lookupTarget(tripleStr, Error);

    // Print an error and exit if we couldn't find the requested target.
    // This generally occurs if we've forgotten to initialise the
    // TargetRegistry or we have a bogus target triple.
    if (!Target) 
    {
        fprintf(stdout, "IR ERROR: Could not find requested target.");
        assert(0);
    }

    auto CPU = "generic";
    auto Features = "";

    llvm::Triple TargetTriple(tripleStr);

    TargetOptions opt;
    auto TargetMachine = Target->createTargetMachine(TargetTriple, CPU, Features, opt, Reloc::PIC_);

    
    TheModule->setDataLayout(TargetMachine->createDataLayout());
    TheModule->setTargetTriple(TargetTriple);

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
    TheModule->print(outs(), nullptr);

    // Run optimizations
    // llvm_optimizaitons(*MainFunc);


    // fprintf(stdout, "\n\nPOST OPTIMIZATIONS: \n\n");
    // TheModule->print(outs(), nullptr);


    std::string VerifyErr;
    raw_string_ostream VerifyStream(VerifyErr);
    if (verifyModule(*TheModule, &VerifyStream)) 
    {
        fprintf(stderr, "Module verification failed:\n%s\n", VerifyErr.c_str());
        return;
    }
    
    // Defaulting to "a.out" unless specifed
    auto Filename = "a.out"; 
    std::error_code EC;
    
    {    
        // defining where we write a file to
        raw_fd_ostream dest(Filename, EC, sys::fs::OF_None | sys::fs::OF_Text);
        if (EC) 
        {
            fprintf(stderr, "Could not open file: %s\n", EC.message().c_str());
            return;
        }


        legacy::PassManager pass;
        auto FileType = CodeGenFileType::ObjectFile;

        if (TargetMachine->addPassesToEmitFile(pass, dest, nullptr, FileType)) 
        {
            fprintf(stderr, "TargetMachine can't emit a file of this type\n");
            assert(0);
        }

        pass.run(*TheModule);
        dest.flush();
        dest.close();

        // Link the object file to create an executable
        if (!linkWithSystemCall("./test.o", "test"))
        {
            fprintf(stderr, "ERROR: Unable to link via system call.\n");
            assert(0);
        }
    }
}
