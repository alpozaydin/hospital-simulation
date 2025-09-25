#ifndef SORTED_LIST_IMPL_H
#define SORTED_LIST_IMPL_H

/// There is no dummy node in this implementation

template<class T>
SortedListNode<T>::SortedListNode(T* itemIn,
                                  SortedListNode* nextNodeIn,
                                  SortedListNode* prevNodeIn)
    : item(itemIn)
    , next(nextNodeIn)
    , prev(prevNodeIn)
{}

template<class T>
SortedList<T>::SortedList()
    : head(NULL)
    , back(NULL)
{}

template<class T>
SortedList<T>::SortedList(const SortedList& other) // Copy constructor
    : head(NULL)
    , back(NULL)
{
    // TODO: Implement

    if (other.head == NULL) // If the other list is empty, return
    {
        return; // head and back are already NULL, so no need to do anything else
    }

    // To have a deep copy, we need to allocate new nodes and copy the items, not just copy the pointers, and then give the pointers to the new nodes as a parameter
    head = new SortedListNode<T>(new T(*(other.head->item))); // initialize the head of this list
    SortedListNode<T>* temp = head; // to iterate through this list
    SortedListNode<T>* temp_other = other.head->next; // to iterate through the other list

    while (temp_other != NULL) // iterate through the other list
    {
        temp->next = new SortedListNode<T>(new T(*(temp_other->item)), NULL, temp); // First, allocate new T object, then allocate new node -> to have a deep copy
        temp = temp->next;
        temp_other = temp_other->next;
    }

    back = temp; // the last node is the back of this list
}

template<class T>
SortedList<T>& SortedList<T>::operator=(const SortedList& other)
{
    // TODO: Implement

    if (this == &other) // If the two lists are the same, return this list immediately
    {
        return *this;
    }

    // Pointers for the new list
    SortedListNode<T>* newHead = nullptr;
    SortedListNode<T>* newBack = nullptr;

    try
    {
        if (other.head != NULL) // If the other list is not empty
        {
            // Allocate the new list
            SortedListNode<T>* temp = other.head;
            newHead = new SortedListNode<T>(new T(*(temp->item))); // Allocate the new head
            SortedListNode<T>* temp2 = newHead; // Pointer to iterate through the new list

            while (temp->next != NULL) 
            {
                temp = temp->next;
                temp2->next = new SortedListNode<T>(new T(*(temp->item)), nullptr, temp2); // Allocate new node, link it to the previous node
                temp2 = temp2->next;
            }
            newBack = temp2; // the last node is the back of the new list
        }

        // Delete the old list after successful allocation
        SortedListNode<T>* temp_to_delete = head;
        while (temp_to_delete != NULL)
        {
            // First delete the object that the item points to
            delete temp_to_delete->item;
            SortedListNode<T>* temp = temp_to_delete;
            temp_to_delete = temp_to_delete->next;
            delete temp;
        }

        // Update head and back to the new list
        head = newHead;
        back = newBack;
        // if other list was empty, head and back are already NULL
    }
    catch (...)
    {
        // Clean up any partially allocated nodes in case of an exception
        while (newHead != nullptr)
        {
            SortedListNode<T>* temp = newHead;
            newHead = newHead->next;
            delete temp;
        }
        throw; // Re-throw the exception
    }

    return *this;
}

template<class T>
SortedList<T>::~SortedList()
{
    // TODO: Implement

    SortedListNode<T>* temp_to_delete = head;
    while (temp_to_delete != NULL)
    {
        // First delete the object that the item points to
        delete temp_to_delete->item;
        SortedListNode<T>* temp = temp_to_delete;
        temp_to_delete = temp_to_delete->next;
        delete temp;
    }
}

template<class T>
void SortedList<T>::InsertItem(T* i)
{
    // TODO: Implement

    if (head == NULL) // If the list is empty
    {
        head = back = new SortedListNode<T>(i);
        return;
    }

    // If the new item is smaller than the head
    if (*i < *head->item)
    {
        SortedListNode<T>* newNode = new SortedListNode<T>(i, head, nullptr);
        head->prev = newNode;
        head = newNode;
        return;
    }

    SortedListNode<T>* temp = head;
    while (temp->next != NULL && *i >= *temp->item)
    {
        temp = temp->next;
    }

    // If the new item is to be inserted at the end
    if (temp->next == NULL && *i >= *temp->item)
    {
        SortedListNode<T>* newNode = new SortedListNode<T>(i, nullptr, temp);
        temp->next = newNode;
        back = newNode; // Update the back pointer
        return;
    }

    // last option: insert in the middle
    if (temp->prev != NULL) {
        SortedListNode<T>* newNode = new SortedListNode<T>(i, temp, temp->prev);
        temp->prev->next = newNode;
        temp->prev = newNode;
    } else {
        // temp->prev is NULL, so we are inserting before the head
        SortedListNode<T>* newNode = new SortedListNode<T>(i, temp, nullptr);
        temp->prev = newNode;
        head = newNode;
    }
}

template<class T>
void SortedList<T>::InsertItemPrior(T* i)
{
    // TODO: Implement

    if (head == NULL) // If the list is empty
    {
        head = back = new SortedListNode<T>(i);
        return;
    }

    // If the new item is smaller than the head
    if (*i <= *head->item)
    {
        SortedListNode<T>* newNode = new SortedListNode<T>(i, head, nullptr);
        head->prev = newNode;
        head = newNode;
        return;
    }

    SortedListNode<T>* temp = head;
    while (temp->next != NULL && *i > *temp->item)
    {
        temp = temp->next;
    }

    // If the new item is to be inserted at the end
    if (temp->next == NULL && *i > *temp->item)
    {
        SortedListNode<T>* newNode = new SortedListNode<T>(i, nullptr, temp);
        temp->next = newNode;
        back = newNode; // Update the back pointer
        return;
    }

    // last option: insert in the middle
    if (temp->prev != NULL) {
        SortedListNode<T>* newNode = new SortedListNode<T>(i, temp, temp->prev);
        temp->prev->next = newNode;
        temp->prev = newNode;
    } else {
        // temp->prev is NULL, so we are inserting before the head
        SortedListNode<T>* newNode = new SortedListNode<T>(i, temp, nullptr);
        temp->prev = newNode;
        head = newNode;
    }
}

template<class T>
T* SortedList<T>::RemoveFirstItem()
{
    // TODO: Implement

    if (head == NULL) // If the list is empty
    {
        return NULL;
    }

    SortedListNode<T>* temp = head;
    T* item_to_return = temp->item;
    head = head->next;
    if (head != NULL)
    {
        head->prev = NULL;
    }
    else // If the list is just made of head node
    {
        back = NULL;
    }

    delete temp;
    return item_to_return;
}

template<class T>
T* SortedList<T>::RemoveFirstItem(int priority)
{
    // TODO: Implement
    if (head == NULL) // Empty list
    {
        return NULL;
    }

    SortedListNode<T>* temp = head;

    // iterate through the list
    while (temp != NULL && *temp->item != priority)
    {
        temp = temp->next;
    }

    // If no item is found with the given priority
    if (temp == NULL)
    {
        return NULL;
    }

    // There is an item with the given priority
    T* item_to_return = temp->item;

    // Update pointers
    if (temp->prev != NULL)
    {
        temp->prev->next = temp->next;
    }
    else // temp == head node
    {
        head = temp->next;
    }

    if (temp->next != NULL)
    {
        temp->next->prev = temp->prev;
    }
    else // temp == back node
    {
        back = temp->prev;
    }

    delete temp;
    return item_to_return;
}

template<class T>
T* SortedList<T>::RemoveLastItem(int priority) // similar to the previous function, but we iterate from the back   
{
    // TODO: Implement

    if (head == NULL) // Empty list
    {
        return NULL;
    }

    SortedListNode<T>* temp = back;

    // iterate through the list
    while (temp != NULL && *temp->item != priority)
    {
        temp = temp->prev;
    }

    // If no item is found with the given priority
    if (temp == NULL)
    {
        return NULL;
    }

    // There is an item with the given priority
    T* item_to_return = temp->item;

    // Update pointers
    if (temp->prev != NULL)
    {
        temp->prev->next = temp->next;
    }
    else // temp == head node
    {
        head = temp->next;
    }

    if (temp->next != NULL)
    {
        temp->next->prev = temp->prev;
    }
    else // temp == back node
    {
        back = temp->prev;
    }

    delete temp;
    return item_to_return;
}

template<class T>
const T* SortedList<T>::FirstItem() const
{
    return (head) ? head->item : NULL;
}

template<class T>
const T* SortedList<T>::LastItem() const
{
    return (back) ? back->item : NULL;
}

template<class T>
bool SortedList<T>::IsEmpty() const
{
    return head == NULL;
}

template<class T>
void SortedList<T>::ChangePriorityOf(int priority, int newPriority)
{
    if (head == nullptr || (priority == newPriority)) // If the list is empty or both priorities are the same -> return;
    {
        return;
    }

    SortedListNode<T>* temp = head;

    if (priority > newPriority)
    {
        // Remove first item with the given priority -> change its priority -> insert it back using InsertItem
        T* item = RemoveFirstItem(priority);
        while (item != nullptr)
        {
            item->setPriority(newPriority);
            InsertItem(item);
            item = RemoveFirstItem(priority);
        }
    }
    else
    {
        // Remove last item with the given priority -> change its priority -> insert it back using InsertItemPrior
        T* item = RemoveLastItem(priority);
        while (item != nullptr)
        {
            item->setPriority(newPriority);
            InsertItemPrior(item);
            item = RemoveLastItem(priority);
        }
    }
}


template<class T>
void SortedList<T>::Split(SortedList& listLeft,
                          SortedList& listRight,
                          int priority)
{
    assert(listLeft.head == NULL);
    assert(listRight.head == NULL);

    SortedListNode<T>* temp = head;
    while (temp)
    {
        if (temp->item->getPriority() < priority) {
            listLeft.InsertItem(temp->item);
        } else {
            listRight.InsertItem(temp->item);
        }
        SortedListNode<T>* temp_to_delete = temp;
        temp = temp->next;
        delete temp_to_delete;
    }
    head = back = NULL;
}

template<class T>
SortedList<T> SortedList<T>::Merge(const SortedList& list0,
                                   const SortedList& list1)
{
    SortedListNode<T>* temp0 = list0.head;
    SortedListNode<T>* temp1 = list1.head;

    SortedList<T> mergedList;

    while (temp0)
    {
        mergedList.InsertItem(new T(*temp0->item));
        temp0 = temp0->next;
    }

    while (temp1)
    {
        mergedList.InsertItem(new T(*temp1->item));
        temp1 = temp1->next;
    }

    return mergedList;
}

#endif
