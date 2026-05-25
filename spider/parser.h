#ifndef PARSER_H
#define PARSER_H
#include <argp.h>
#include <argz.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

struct arguments
{
	char *url;
	bool recursive;
	size_t level;
	char *folder_path;
	char *argz;
	size_t argz_len;
};

/* Program documentation. */
static char doc[] = "The spider program allow you to extract all the images \
  from a website, recursively, by providing a url as a parameter";

/* A description of the arguments we accept. */
static char args_doc[] = "[-rlp] URL";

static const char doc_recursive[]
	= "Recursively downloads the images in a URL received as a parameter.\n";

static const char doc_level[]
	= "Indicates the maximum depth level of the recursive download. If not "
	  "indicated, it will be 5.\n";

static const char doc_path[]
	= "Indicates the path where the downloaded files will be saved. If not "
	  "specified, ./data/ will be used.\n";

/* The options we understand. */
static struct argp_option options[]
	= { { "recursive", 'r', 0, 0, doc_recursive, 0 },
		{ "level", 'l', "int", 0, doc_level, 0 },
		{ "path", 'p', "FILE", 0, doc_path, 0 },
		{ 0 } };

error_t parse_opt (int key, char *arg, struct argp_state *state);
#endif // PARSER_H
