#ifndef FELIX_PROTECT_H
#define FELIX_PROTECT_H

/* Ask for a 6-digit code from the manual's code ledger; returns only once the
 * correct code is entered. Stirs the shared random seed while waiting. */
void copy_protection(unsigned int *seed);

#endif
