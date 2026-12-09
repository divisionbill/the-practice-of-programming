The full implementation of the linked-list with the operations and tests of the exercises 2.7 to 2.10
can be found here at the linked-list directory.

Exercise 2-7. lmplement some of the other list operators: copy. merge. split, insert
before or after a specific item. How do the two insertion operations differ in diffi-
culty? How much can you use the routines we've written, and how much must you
create yourself?

For insertions, insertafter is easier than insertbefore, because there is not the special
case for when inserting at the head.

For `merge` I could reuse `copy` and `addend` to make an merged copy of the lists.

Exercise 2-8. Write recursive and iterative versions of reverse. which reverses a
list. Do not create new list items: re-use the existing ones.

Here the trick is to write first the iterative version, once you understand it it 
becomes easier to write the recursive version.

Exercise 2-9. Write a generic L i s t type for C. The easiest way is to have each list
item hold a voids, that points to the data. Do the same for C++ by defining a template
and for Java by defining a class that holds lists of type Object. What are the
strengths and weaknesses of the various languages for this job?

I did not write the C++ or Java version, these languages has better support for generics
via templates.

Exercise 2-10. Devise and implement a set of tests for verifying that the list routines
you write are correct. Chapter 6 discusses strategies for testing.
