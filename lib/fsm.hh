#ifndef H_FSM
#define H_FSM

/** \ingroup payload
 * \file fsm.h
 * File state machine to handle a payload within an rpm package.
 */

#include <rpm/rpmfi.h>
#include <rpm/rpmcallback.h>

typedef struct rpmpsm_s * rpmpsm;

/**
 * Execute a file actions for package
 * @param ts		transaction set
 * @param te		transaction set element
 * @param files		transaction element file info
 * @param psm		owner psm (or NULL)
 * @param[out] failedFile	pointer to first file name that failed (malloced)
 * @return		0 on success
 */

int rpmPackageFilesInstall(rpmts ts, rpmte te, rpmfiles files,
              rpmpsm psm, char ** failedFile);

int rpmPackageFilesRemove(rpmts ts, rpmte te, rpmfiles files,
              rpmpsm psm, char ** failedFile);

/* Unit of comparing and writing payload data against cloned data */
#define CLONE_BLOCK 4096

/*
 * Only keep the clone when most of the start of the file matches it: sharing
 * just a few blocks saves little I/O but costs metadata and fragmentation.
 */
#define CLONE_MIN_SHARED_PCT	75
#define CLONE_MIN_SHARED	(4 * CLONE_BLOCK)

int rpmfiArchiveReadToFilePsm(rpmfi fi, FD_t fd, int nodigest, int cloned,
			      rpmpsm psm);

void rpmpsmNotify(rpmpsm psm, rpmCallbackType what, rpm_loff_t amount);

#endif	/* H_FSM */
