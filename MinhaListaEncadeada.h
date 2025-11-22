#ifndef MINHALISTAENCADEADA_H
#define MINHALISTAENCADEADA_H

#include "ListaEncadeadaAbstrata.h"

template <typename T>
class MinhaListaEncadeada :  public ListaEncadeadaAbstrata<T>
{
    public:
    //implemente aqui
    /**
     * @brief Destrutor. Destroi todos os elementos da lista
     */
    virtual ~MinhaListaEncadeada(){
        //escreva o algoritmo esperado
        Elemento<T> *atual = this->_primeiro;

        while(atual != nullptr){
            Elemento<T> *rfproxima = atual->proximo;
            delete atual;
            atual = rfproxima;
        }
        this->_tamanho = 0;
        this->_primeiro = nullptr; 
    }

    /**
     * @brief Obtém a quantidade de itens na lista.
     * 
     * @return Um inteiro maior ou igual a 0.
     */
    virtual std::size_t tamanho() const
    {
        //substitua a linha abaixo pelo algoritmo esperado
        return this->_tamanho;
    };
    
    /**
     * @brief Indica se há algum item na lista ou não.
     * 
     * @return false se houver algum item na lista; true caso contrário.
     */
    virtual bool vazia() const 
    {
        //substitua a linha abaixo pelo algoritmo esperado
        return this->_tamanho == 0;
    };

    /**
     * @brief Obtém a posição de um item na lista. Lança
     * ExcecaoListaEncadeadaVazia caso a lista esteja vazia ou
     * ExcecaoDadoInexistente caso o item não esteja contido na lista.
     * 
     * @param dado O item cuja posição deseja-se obter.
     * @return Um inteiro na faixa [0, tamanho); se houver mais que um mesmo
     * item na lista, a posição da primeira ocorrência.
     */
    virtual std::size_t posicao(T dado) const 
    {
        Elemento<T> *posic = new Elemento<T>(dado,nullptr);
        posic = this->_primeiro;
        int n;
        //substitua a linha abaixo pelo algoritmo esperado
        if (tamanho() == 0){
           throw ExcecaoListaEncadeadaVazia();
        }
        for ( n = 0; n < tamanho(); n++){
            if (posic->dado == dado){
                return n;
            }
            posic = posic->proximo;
        }
        throw ExcecaoDadoInexistente();
    };
    
    /**
     * @brief Indica se um dado item está contido na lista ou não.
     * 
     * @param dado O item sendo buscado.
     * @return true se o item está contido na lista; false caso contrário.
     */
    virtual bool contem(T dado) const
    {
        //substitua a linha abaixo pelo algoritmo esperado
       Elemento<T> *tem = new Elemento<T>(dado,nullptr);
       tem = this ->_primeiro;
        for (int i = 0; i < tamanho(); i++)
        {
            if ( tem->dado == dado)
            {
                return true;
            }
            tem = tem->proximo;
        }
        return false;
    }

    /**
     * @brief Insere um item no início da lista.
     * 
     * @param dado O item sendo inserido.
     */
    virtual void inserirNoInicio(T dado) 
    {
        //escreva o algoritmo esperado
        Elemento<T>* novo = new Elemento<T>(dado,nullptr);
        if(vazia()){
            novo->dado = dado;
            this->_primeiro = novo;
        }
        else{
            novo->dado = dado;
            novo->proximo = this->_primeiro;
            this->_primeiro = novo; 
        }
        this->_tamanho++;
    };

    /**
     * @brief Insere um item em uma posição específica da lista. Lança
     * ExcecaoPosicaoInvalida caso a posição não esteja na faixa
     * [0, tamanho].
     * 
     * @param posicao Um inteiro dentro da faixa [0, tamanho]. Ao se inserir em
     * uma posição já ocupada, a posição do item que já estava naquela posição
     * será posicao + 1; inserir-se na posicao tamanho significa inserir-se no
     * fim da lista.
     * @param dado O item sendo inserido.
     */
    virtual void inserir(std::size_t posicao, T dado)
    {
        //escreva o algoritmo esperado
        if(posicao > tamanho()){
            throw ExcecaoPosicaoInvalida();
        }
        if(posicao == 0){
           inserirNoInicio(dado);
           return;
        }
        if(posicao == tamanho()){
            inserirNoFim(dado);
            return;
        }
        Elemento<T> *antesPosi = this->_primeiro;
        for(int i = 0; i < posicao - 1; i++){
            antesPosi = antesPosi->proximo;
        }
        Elemento<T> *novo = new Elemento<T>(dado,antesPosi->proximo);
        antesPosi->proximo = novo;
        this->_tamanho++;
    };


    /**
     * @brief Insere um item no fim da lista.
     * 
     * @param dado O item sendo inserido.
     */
    virtual void inserirNoFim(T dado) 
    {
        //escreva o algoritmo esperado
        if(vazia()){
            inserirNoInicio(dado);
            return;
        }
        Elemento<T>* novo1 = new Elemento<T>(dado,nullptr);
        Elemento<T>* ultimo = this->_primeiro;
        for(int i = 0; i < this->_tamanho; i++){
            
            if(ultimo->proximo == nullptr){
                ultimo->proximo = novo1;
                this->_tamanho++;
                return;
            }
            ultimo = ultimo->proximo;
        }
    };

    /**
     * @brief Remove o primeiro item da lista. Lança ExcecaoListaEncadeadaVazia
     * caso não haja nenhum item na lista.
     * 
     * @return O item removido.
     */
    virtual T removerDoInicio()
    {
        //substitua a linha abaixo pelo algoritmo esperado
        
        T removido;
        if(tamanho() == 0){
            throw ExcecaoListaEncadeadaVazia();
        }
        else{
            Elemento<T> *remove_I = this->_primeiro;
            removido = remove_I->dado;
            this->_primeiro = remove_I->proximo;
            delete remove_I;
            this->_tamanho--;
        }
        return removido;
    };

    /**
     * @brief Remove um item de uma posição específica da lista. Lança
     * ExcecaoPosicaoInvalida caso a posição não esteja na faixa [0, tamanho).
     * 
     * @param posicao Um inteiro dentro da faixa [0, tamanho).
     * @return O item removido.
     */
    virtual T removerDe(std::size_t posicao)
    {
        //substitua a linha abaixo pelo algoritmo esperado
        T remova;
        if(posicao >= this->_tamanho){
            throw ExcecaoPosicaoInvalida();
        }
        if(posicao == 0){
            remova = removerDoInicio();
            return remova;
        }
        if(posicao > 0 || posicao < this->_tamanho-1 ){
            Elemento<T> *remove_E = this->_primeiro;
            Elemento<T> *aux_r = this->_primeiro;
            
            for(int n = 1; n < posicao; n++){
                aux_r = aux_r->proximo;
            }

            remove_E = aux_r->proximo;
            remova = remove_E->dado;
            aux_r->proximo = remove_E->proximo;
            delete remove_E;
            this->_tamanho--;
           return remova;
        }
        return remova;
    };

    /**
     * @brief Remove o último item da lista. Lança ExcecaoListaEncadeadaVazia
     * caso não haja nenhum item na lista.
     * 
     * @return O item removido.
     */
    virtual T removerDoFim()
    {
        //substitua a linha abaixo pelo algoritmo esperado
        int i;
        T removido;
        if(tamanho() == 0){
            throw ExcecaoListaEncadeadaVazia();
        }
        else if(this->_tamanho > 1){ 
            Elemento<T> *remove_U = this->_primeiro;
            Elemento<T> *remove_F = this->_primeiro;
            for(int i = 1; i < this->_tamanho-1; i++){
                remove_U = remove_U->proximo;
            } 
            remove_F = remove_U->proximo;
            removido = remove_F->dado;
            remove_U->proximo = remove_F->proximo;
            delete remove_F;
            this->_tamanho--;
            return removido;
        }
        else if(this->_tamanho == 1){
            removido = removerDoInicio();
            return removido;
        }
        return removido;
    };

    /**
     * @brief Remove um item específico da lista. Lança
     * ExcecaoListaEncadeadaVazia caso não haja nenhum item na lista ou
     * ExcecaoDadoInexistente caso o item não esteja contido na lista.
     * 
     * @param dado O item a ser removido. Se houver mais que um item com
     * o mesmo valor, remove a primeira ocorrência.
     */
    virtual void remover(T dado)
    {
        //escreva o algoritmo esperado
        size_t remover_P;
        remover_P = this->posicao(dado);
        removerDe(remover_P);
    };
};

#endif