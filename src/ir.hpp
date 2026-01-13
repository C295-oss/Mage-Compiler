#include <memory>
#include <map>
#include <cassert>

#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/Module.h>
#include <llvm/IR/Value.h>
#include <llvm/IR/Verifier.h>
#include <llvm/Passes/PassBuilder.h>
#include <llvm/Passes/StandardInstrumentations.h>
#include <llvm/IR/PassManager.h>

#include "ast.h"


// Object that owns a lot of core LLVM data structures, such
// as type and constant value tables.
static std::unique_ptr<llvm::LLVMContext> TheContext;

// Makes it easy to generate LLVM instructions.
// IRBuilder keep track of current place to insert instructions
// Has methods to create new ones
static std::unique_ptr<llvm::IRBuilder<>> Builder;

// Contains functions and global variables.
// Top-level structure LLVM IR uses to contain code. 
static std::unique_ptr<llvm::Module> TheModule;

// Keeps track of which values are defined in the current scope
// and what their LLVM representation is (it's a symbol table).
static std::map<std::string, llvm::Value *> NamedValues;

void llvm_optimizaitons();

void ast_to_ir(program* p, std::string exe_name = "a");

