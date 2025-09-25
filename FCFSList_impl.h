#ifndef FCFS_LIST_IMPL_H
#define FCFS_LIST_IMPL_H

template<class T>
FCFSNode<T>:: FCFSNode(const T& t, FCFSNode* node)
    : item(t)
    , next(node)
{}

// ============================ //
template<class T>
FCFSList<T>::FCFSList()
    : head(NULL)
{
    // Using a dummy node
    head = new FCFSNode<T>(T());
}

template<class T>
FCFSList<T>::FCFSList(const FCFSList& other)
{
    // TODO: Implement

    head = new FCFSNode<T>(T()); // Create the dummy node in any case 

    // check if the other list is empty
    if (other.head == NULL || other.head->next == NULL) // If the other list is empty or just made of a dummy node, return;
    {
        return;
    }
    
    FCFSNode<T>* otherNode = other.head->next; // Skip the dummy node of the other list
    FCFSNode<T>* thisNode = head; // Create a dummy node for this list
    
    while (otherNode != NULL)
    {
        thisNode->next = new FCFSNode<T>(otherNode->item);
        thisNode = thisNode->next;
        otherNode = otherNode->next;
    }
}

template<class T>
FCFSList<T>& FCFSList<T>::operator=(const FCFSList& other)
{
    // TODO: Implement
    if (this == &other) // If the two lists are the same, return this list
    {
        return *this;
    }

    FCFSNode<T>* temp = head;

    while (temp != NULL) // Delete all nodes
    {
        FCFSNode<T>* temp2 = temp;
        temp = temp -> next;
        delete temp2;
    }

    head = new FCFSNode<T>(T()); // Create a dummy node for this list
    FCFSNode<T>* otherNode = other.head->next; // Skip the dummy node of the other list
    FCFSNode<T>* thisNode = head; 

    while (otherNode != NULL)
    {
        thisNode->next = new FCFSNode<T>(otherNode->item);
        thisNode = thisNode->next;
        otherNode = otherNode->next;
    }
    return *this;
}

template<class T>
FCFSList<T>::~FCFSList() // Should we delete the dummy node? : Yes, we should delete the dummy node
{
    // TODO: Implement

    FCFSNode<T>* temp = head;
    while (temp != NULL) // Delete all nodes
    {
        FCFSNode<T>* temp2 = temp;
        temp = temp -> next;
        delete temp2;
    }
}

template<class T>
void FCFSList<T>::Enqueue(const T& item) // Could use tail-node optimization: keeping a pointer to the last node.
{
    // TODO: Implement
    FCFSNode<T>* temp = head;
    while (temp -> next != NULL) // Traverse to the last node
    {
        temp = temp -> next;
    }
    temp -> next = new FCFSNode<T>(item);
}

template<class T>
T FCFSList<T>::Dequeue()
{
    // TODO: Implement
    if (head -> next != NULL) // If the list is not empty
    {
        FCFSNode<T>* temp = head -> next;
        T item = temp -> item;
        head -> next = temp -> next;

        // delete the dequeued node
        delete temp;

        return item; // Return the item? 
        // item's type is T
    }
    return T(); // Return a default value of T -> T must have a default constructor
}

template<class T>
bool FCFSList<T>::IsEmpty() const
{
    return head -> next == NULL; // skipping the dummy node
}

#endif
