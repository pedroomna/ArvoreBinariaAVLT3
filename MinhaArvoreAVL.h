#ifndef MINHA_ARVORE_AVL_HPP
#define MINHA_ARVORE_AVL_HPP

#include "ArvoreBinariaDeBusca.h"

/**
 * @brief Representa uma árvore AVL.
 *
 * @tparam T O tipo de dado guardado na árvore.
 */
template <typename T>
class MinhaArvoreAVL final : public ArvoreBinariaDeBusca<T>
{
    
    virtual ~MinhaArvoreAVL(){
        // escreva o algoritmo esperado
        this->apagarArvore(this->raiz);
    };
    void apagarArvore(Nodo<T>* nodo){
        if(nodo != nullptr){
            apagarArvore(nodo->filhoDireita);
            apagarArvore(nodo->filhoEsquerda);
            delete nodo;
        }
    }

    /**
     * @brief Verifica se a arvore esta vazia
     * @return Verdade se a arvore esta vazia.
     */
    virtual bool vazia() const
    {
        // substitua a linha abaixo pelo algoritmo esperado
        return this->raiz == nullptr;
    };

    /**
     * @brief Retornar quantidade de chaves na arvore
     * @return Numero natural que representa a quantidade de chaves na arvore
     */
    virtual int quantidade() const
    {
        // substitua a linha abaixo pelo algoritmo esperado
       return this->quantNodos(this->raiz);
    };
    
    int quantNodos(Nodo<T>* nodo) const{
        if(nodo == nullptr){
            return 0;
        }
        return 1 + quantNodos(nodo->filhoEsquerda) + quantNodos(nodo->filhoDireita);
    };
    

    /**
     * @brief Verifica se a arvore contem uma chave
     * @param chave chave a ser procurada na arvore
     * @return Verdade se a arvore contem a chave
     */
    virtual bool contem(T chave) const
    {
        // substitua a linha abaixo pelo algoritmo esperado
        return this->buscar(this->raiz, chave);
    };
    Nodo<T>* buscar(Nodo<T>* nodo, T chave) const
    {
        if(nodo == nullptr || nodo->chave == chave){
            return nodo;
        }
        else if(chave < nodo->chave){
            return buscar(nodo->filhoEsquerda, chave);
        }
        return buscar(nodo->filhoDireita, chave);
    }

    /**
     * @brief Retorna a altura da (sub)arvore
     * @param chave chave que é raiz da (sub)arvore cuja altura queremos.
     * @return Numero inteiro representando a altura da (subarvore). Se chave nao esta na arvore, retorna std::nullopt
     */
     //funcao para altura
    virtual std::optional<int> altura(T chave) const
    {
        // substitua a linha abaixo pelo algoritmo esperado
        Nodo<T>* nodo = this->raiz;
        while(nodo){
            if(chave < nodo->chave){
                nodo = nodo->filhoEsquerda;
            }
            else if(chave > nodo->chave){
                nodo = nodo->filhoDireita;
            }
            else{
                return nodo->altura;
            }
        }
        return std::nullopt;
    };
    
    int altura(Nodo<T>* nodo) const
    {
        if(nodo == nullptr){
            return -1;
        }
        return nodo->altura;
    }
    void alturaAtual(Nodo<T>* nodo){
        if(nodo == nullptr){
            return;
        }
        nodo->altura = 1 + std::max(altura(nodo->filhoEsquerda),altura(nodo->filhoDireita));
    }
    
    //funcao para calcular altura maior
    int max(T esquerda, T direita) const
    {
        if(esquerda > direita){
            return esquerda;
        }
        else{
            return direita;
        }
    };

    /**
     * @brief Insere uma chave na arvore
     * @param chave chave a ser inserida
     */
   virtual void inserir(T chave){
        // escreva o algoritmo esperado
        this->raiz = inserirRecursivo(this->raiz, chave);
    };

    Nodo<T>* inserirRecursivo(Nodo<T>* nodo, T chave)
    {
        if(nodo == nullptr){
            Nodo<T>* novo = new Nodo<T>;
            novo->chave = chave;
            return novo;
        }
        else if(chave < nodo->chave){
            nodo->filhoEsquerda = inserirRecursivo(nodo->filhoEsquerda, chave);
        }
        else if(chave > nodo->chave){
            nodo->filhoDireita = inserirRecursivo(nodo->filhoDireita, chave);
        }
        // chave ja existe na arvore
        else{
            return nodo;
        }
        //atualizar altura
        alturaAtual(nodo);
        return Balancear(nodo);
    };
    
    /**
     * @brief Remove uma chave da arvore
     * @param chave chave a removida
     */
    virtual void remover(T chave){
        // escreva o algoritmo esperado
        this->raiz = RemoverRecursivo(this->raiz, chave);
        
    };
    
    Nodo<T>* RemoverRecursivo(Nodo<T>* nodo, T chave){
        if(nodo == nullptr){
            return nodo;
        }
        if(chave < nodo->chave){
            nodo->filhoEsquerda = RemoverRecursivo(nodo->filhoEsquerda, chave);
        }
        else if(chave > nodo->chave){
            nodo->filhoDireita = RemoverRecursivo(nodo->filhoDireita, chave);
        }
        else{
            
            if(nodo->filhoEsquerda == nullptr){
                Nodo<T>* aux = nodo->filhoDireita;
                delete nodo;
                return aux;
            }
            else if(nodo->filhoDireita == nullptr){
                Nodo<T>* aux = nodo->filhoEsquerda;
                delete nodo;
                return aux;
            }
            else{
                Nodo<T>* aux = nodo->filhoDireita;
                while(aux->filhoEsquerda != nullptr){
                    aux =  aux->filhoEsquerda;
                }
                nodo->chave = aux->chave;
                nodo->filhoDireita = RemoverRecursivo(nodo->filhoDireita, aux->chave);
            }
        }
        
        //balanceamento de arvore
        alturaAtual(nodo);
        return Balancear(nodo);
    };


    
    
    int fatorDeBalanceamento(Nodo<T>* nodo) const
    {
        if(nodo == nullptr){
            return 0;
        }
        return altura(nodo->filhoEsquerda) - altura(nodo->filhoDireita);
    };
    
    Nodo<T>* RotacaoEsquerda(Nodo<T>* nodo)
    {
        Nodo<T>* novo = nodo->filhoDireita;
        nodo->filhoDireita = novo->filhoEsquerda;
        novo->filhoEsquerda = nodo;
        nodo->altura = 1 + std::max(altura(nodo->filhoEsquerda),altura(nodo->filhoDireita));
        novo->altura = 1 + std::max(altura(novo->filhoEsquerda),altura(novo->filhoDireita));
        
        return novo;
    };
    
    Nodo<T>* RotacaoDireita(Nodo<T>* nodo)
    {
        Nodo<T>* novo = nodo->filhoEsquerda;
        nodo->filhoEsquerda = novo->filhoDireita;
        novo->filhoDireita = nodo;
        nodo->altura = 1 + std::max(altura(nodo->filhoEsquerda),altura(nodo->filhoDireita));
        novo->altura = 1 + std::max(altura(novo->filhoEsquerda),altura(novo->filhoDireita));
        
        return novo;
    };
    
    Nodo<T>* RotacaoDireitaEsquerda(Nodo<T>* nodo)
    {
        nodo->filhoDireita = RotacaoDireita(nodo->filhoDireita);
        return RotacaoEsquerda(nodo);
    };
    
    Nodo<T>* RotacaoEsquerdaDireita(Nodo<T>* nodo)
    {
        nodo->filhoEsquerda = RotacaoEsquerda(nodo->filhoEsquerda);
        return RotacaoDireita(nodo);
    };
    
    Nodo<T>* Balancear(Nodo<T>* nodo){
        if(fatorDeBalanceamento(nodo) > 1){
            if(fatorDeBalanceamento(nodo->filhoEsquerda) < 0){
                return RotacaoEsquerdaDireita(nodo);
            }
            else{
                return RotacaoDireita(nodo);
            }
        }
        else if(fatorDeBalanceamento(nodo) < -1){
            if(fatorDeBalanceamento(nodo->filhoDireita) > 0){
                return RotacaoDireitaEsquerda(nodo);
            }
            else{
                return RotacaoEsquerda(nodo);
            }
        }
        return nodo;
    };


    /**
     * @brief Busca a chave do filho a esquerda de uma (sub)arvore
     * @param chave chave da arvore que eh pai do filho a esquerda
     * @return Chave do filho a esquerda. Se chave nao esta na arvore, retorna std::nullopt
     */
    virtual std::optional<T> filhoEsquerdaDe(T chave) const
    {
        // substitua a linha abaixo pelo algoritmo esperado
        Nodo<T>* nodo = this->raiz;
        while(nodo){
            if(chave == nodo->chave){
                if(nodo->filhoEsquerda != nullptr){
                    return nodo->filhoEsquerda->chave;
                }
                else{
                    return std::nullopt;
                }
            }
            else if(chave < nodo->chave){
                nodo = nodo->filhoEsquerda;
            }
            else{
                nodo = nodo->filhoDireita;
            }
        }
        return std::nullopt;
    };

    /**
     * @brief Busca a chave do filho a direita de uma (sub)arvore
     * @param chave chave da arvore que eh pai do filho a direita
     * @return Chave do filho a direita. Se chave nao esta na arvore, retorna nullptr
     */
    virtual std::optional<T> filhoDireitaDe(T chave) const
    {
        // substitua a linha abaixo pelo algoritmo esperado
        Nodo<T>* nodo = this->raiz;
        while(nodo){
            if(chave == nodo->chave){
                if(nodo->filhoDireita != nullptr){
                    return nodo->filhoDireita->chave;
                }
                else{
                    return std::nullopt;
                }
            }
            else if(chave < nodo->chave){
                nodo = nodo->filhoEsquerda;
            }
            else{
                nodo = nodo->filhoDireita;
            }
        }
        return std::nullopt;
    };

    Nodo<T>* buscarNodo(T chave) const{
        Nodo<T>* nodo = this->raiz;
        while(nodo != nullptr){
            if(chave < nodo->chave){
                nodo = nodo->filhoEsquerda;
            }
            else if(chave > nodo->chave){
                nodo = nodo->filhoDireita;
            }
            else{
                return nodo;
            }
        }
        return nullptr;
    }


    /**
     * @brief Lista chaves visitando a arvore em ordem
     * @return Lista encadeada contendo as chaves em ordem.
     */
    virtual ListaEncadeadaAbstrata<T> *emOrdem() const
    {
        // substitua a linha abaixo pelo algoritmo esperado
        MinhaListaEncadeada<T>* lista = new MinhaListaEncadeada<T>();
        this->emOrdemRecursiva(this->raiz, lista);
        return lista;
    };
    void emOrdemRecursiva(Nodo<T>* nodo, MinhaListaEncadeada<T>* lista) const
    {
        if(nodo != nullptr){
            emOrdemRecursiva(nodo->filhoEsquerda, lista);
            lista->inserirNoFim(nodo->chave);
            emOrdemRecursiva(nodo->filhoDireita, lista);
        }
    }

    /**
     * @brief Lista chaves visitando a arvore em pre-ordem
     * @return Lista encadeada contendo as chaves em pre-ordem.
     */
    virtual ListaEncadeadaAbstrata<T> *preOrdem() const
    {
        // substitua a linha abaixo pelo algoritmo esperado
        MinhaListaEncadeada<T>* lista = new MinhaListaEncadeada<T>();
        this->preOrdemRecursiva(this->raiz, lista);
        return lista;
    };
    void preOrdemRecursiva(Nodo<T>* nodo, MinhaListaEncadeada<T>* lista) const
    {
        if(nodo != nullptr){
            lista->inserirNoFim(nodo->chave);
            preOrdemRecursiva(nodo->filhoEsquerda, lista);
            preOrdemRecursiva(nodo->filhoDireita, lista);
        }
    }

    /**
     * @brief Lista chaves visitando a arvore em pos-ordem
     * @return Lista encadeada contendo as chaves em pos ordem.
     */
    virtual ListaEncadeadaAbstrata<T> *posOrdem() const
    {
        // substitua a linha abaixo pelo algoritmo esperado
        MinhaListaEncadeada<T>* lista = new MinhaListaEncadeada<T>();
        this->posOrdemRecursiva(this->raiz, lista);
        return lista;
    };
    void posOrdemRecursiva(Nodo<T>* nodo, MinhaListaEncadeada<T>* lista) const
    {
        if(nodo != nullptr){
            posOrdemRecursiva(nodo->filhoEsquerda, lista);
            posOrdemRecursiva(nodo->filhoDireita, lista);
            lista->inserirNoFim(nodo->chave);
        }
    }
};

#endif