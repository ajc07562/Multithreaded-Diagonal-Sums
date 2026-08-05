Anthony Copeland (811-217-718)

To compile the program use the command below:

make


To run the program use the command below:

make run


Reported finding are below:

I found that increasing the number of threads used to compute
small grids slowed the computation time. I believe that this is
primarily because the program works faster when there is one thread
of execution on smaller grids since it spends less time and complexity
opposed to take extra steps of dividing up the work between more threads
and finding the starting point for each additional thread. More threads
make computatation time faster when computing on bigger grids, because
there are additional counters looking for diagonal sums opposed to only
one computing for an entire massive grid.
