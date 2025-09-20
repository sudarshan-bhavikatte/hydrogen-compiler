#pragma once

#include <cassert>
#include <unordered_map>
#include <sstream>
#include <string>
#include <iostream>
#include <cstdlib>
#include <variant>

#include "parser.hpp"
using namespace std;

class Generator {
public:
    explicit Generator(NodeProg prog)
        : m_prog(move(prog))
    {}

    void gen_term(const NodeTerm* term) {
        struct TermVisitor {
            Generator* gen;
            void operator()(NodeTermINT_LIT* term_int_lit) const{
                gen->m_output << "    mov rax, " << term_int_lit->INT_LIT.value.value() << "\n";
                gen->push("rax");
            }
          void operator()(NodeTermIDENT* term_ident) const {
                if (!gen->m_vars.contains(term_ident->IDENT.value.value())) {
                    cerr << "undefined variable "
                         << term_ident->IDENT.value.value() << "\n";
                    exit(EXIT_FAILURE);
                }
                const auto& var = gen->m_vars.at(term_ident->IDENT.value.value());
                stringstream offset;
                offset << "QWORD [rsp + "
                       << (gen->m_stack_size - var.stack_loc - 1) * 8 << "]";
                gen->push(offset.str());
            }
        };
        TermVisitor visitor({.gen = this});
        visit(visitor, term->vari);
    }

    void gen_expr(const NodeExpr* expr) {
        struct ExprVisitor {
            Generator* gen;

            void operator()(const NodeTerm* term) {
                gen->gen_term(term);
            }

            void operator()(const NodeBinExpr* bin_expr) {
                gen->gen_expr(bin_expr->add->lhs);
                gen->gen_expr(bin_expr->add->rhs);
                gen->pop("rax");
                gen->pop("rbx");
                gen->m_output << "    add rax, rbx\n";
                gen->push("rax");
            }
        };
        ExprVisitor visitor { this };
        std::visit(visitor, expr->vari);
    }

    void gen_scope(const NodeScope* scope) {
        for (const auto& stmt : scope->stmts) {
            gen_stmt(&stmt);
        }
    }

    void gen_stmt(const NodeStmt* stmt) {
        struct StmtVisitor {
            Generator* gen;
            void operator()(const NodeStmtExit* stmt_exit) const {
                gen->gen_expr(stmt_exit->expr);
                gen->m_output << "    mov rax, 60\n";
                gen->pop("rdi");
                gen->m_output << "    syscall\n";
            }
            void operator()(const NodeStmtLet* stmt_let) {
                if (gen->m_vars.contains(stmt_let->ident.value.value())) {
                    cerr << "Cannot use the same variable name more than once: "
                         << stmt_let->ident.value.value() << "\n";
                    exit(EXIT_FAILURE);
                }
                gen->m_vars.insert({ stmt_let->ident.value.value(),
                                     vari { .stack_loc = gen->m_stack_size } });
                gen->gen_expr(stmt_let->expr);
            }
            void operator()(const NodeStmtIf* stmt_if) {
                gen->gen_expr(stmt_if->expr);
                gen->pop("rax");
                gen->m_output << "    test rax, rax\n";
                
                if (stmt_if->else_scope.has_value()) {
                    // If-else: need two labels
                    string else_label = gen->create_label();
                    string end_label = gen->create_label();
                    
                    gen->m_output << "    jz " << else_label << "\n";
                    gen->gen_scope(stmt_if->scope);
                    gen->m_output << "    jmp " << end_label << "\n";
                    gen->m_output << else_label << ":\n";
                    gen->gen_scope(stmt_if->else_scope.value());
                    gen->m_output << end_label << ":\n";
                } else {
                    // If only: need one label
                    string end_label = gen->create_label();
                    gen->m_output << "    jz " << end_label << "\n";
                    gen->gen_scope(stmt_if->scope);
                    gen->m_output << end_label << ":\n";
                }
            }
            void operator()(const NodeStmtPrint* stmt_print) {
                gen->gen_expr(stmt_print->expr);
                gen->pop("rax");
                gen->gen_print_int();
            }
        };
        StmtVisitor visitor { this };
        std::visit(visitor, stmt->vari);
    }

    void gen_print_int() {
        // Convert integer in rax to string and print it
        m_output << "    ; Print integer in rax\n";
        m_output << "    mov rbx, rax\n";           // Save original value
        m_output << "    mov rdi, print_buffer\n";  // Point to buffer
        m_output << "    add rdi, 30\n";            // Point near end of buffer
        m_output << "    mov byte [rdi+1], 10\n";   // Add newline after digits
        m_output << "    mov byte [rdi+2], 0\n";    // Null terminator
        
        // Handle zero case
        m_output << "    test rbx, rbx\n";
        string convert_loop = create_label();
        string done_convert = create_label();
        string print_it = create_label();
        
        m_output << "    jnz " << convert_loop << "\n";
        // Zero case
        m_output << "    mov byte [rdi], '0'\n";
        m_output << "    mov rsi, rdi\n";           // Start of string
        m_output << "    mov rdx, 2\n";             // Length: '0' + newline
        m_output << "    jmp " << print_it << "\n";
        
        // Convert digits (reverse order)
        m_output << convert_loop << ":\n";
        m_output << "    mov rax, rbx\n";           // Get current value
        m_output << "    xor rdx, rdx\n";           // Clear rdx for division
        m_output << "    mov rcx, 10\n";            // Divisor
        m_output << "    div rcx\n";                // rax = rax/10, rdx = rax%10
        m_output << "    add rdx, '0'\n";           // Convert remainder to ASCII
        m_output << "    mov [rdi], dl\n";          // Store digit
        m_output << "    dec rdi\n";                // Move to previous position
        m_output << "    mov rbx, rax\n";           // Update value
        m_output << "    test rbx, rbx\n";          // Check if quotient is 0
        m_output << "    jnz " << convert_loop << "\n";
        
        // Calculate length and print
        m_output << "    inc rdi\n";                // Move to first digit
        m_output << "    mov rsi, rdi\n";           // Start of string
        m_output << "    mov rdx, print_buffer\n";  // Calculate length
        m_output << "    add rdx, 32\n";            // End of buffer
        m_output << "    sub rdx, rdi\n";           // Length = end - start
        
        m_output << print_it << ":\n";
        m_output << "    mov rax, 1\n";             // sys_write
        m_output << "    mov rdi, 1\n";             // stdout
        m_output << "    syscall\n";
    }

    string gen_prog() {
        m_output << "section .data\n";
        m_output << "    newline db 10, 0\n";
        m_output << "section .bss\n";
        m_output << "    print_buffer resb 32\n";
        m_output << "section .text\n";
        m_output << "global _start\n";
        m_output << "_start:\n";
        for (const auto& stmt : m_prog.stmts) {
            gen_stmt(&stmt);
        }
        return m_output.str();
    }
private:
    void push(const string& reg) {
        m_output << "    push " << reg << "\n";
        m_stack_size++;
    }
    void pop(const string& reg) {
        m_output << "    pop " << reg << "\n";
        m_stack_size--;
    }
    
    string create_label() {
        stringstream ss;
        ss << "label" << m_label_count++;
        return ss.str();
    }
    
    struct vari {
        size_t stack_loc;
    };

    NodeProg m_prog;
    stringstream m_output;
    size_t m_stack_size = 0;
    size_t m_label_count = 0;
    unordered_map<string, vari> m_vars;
};
