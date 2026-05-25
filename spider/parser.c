#include "parser.h"

/* Used by main to communicate with parse_opt. */
static void
set_recursion (struct arguments *arguments)
{
	arguments->recursive = 1;
	return;
}

/* Parse a single option. */
static void
set_level (struct arguments *arguments, char *arg, struct argp_state *state)
{ /* sets recursion level to the provided number if recursive flag was
		 set. If no number provided, default will be used */
	if (arguments->recursive == 1)
	{
		if (arg) // if an argument was provided
		{
			char *err = NULL;
			unsigned long level = strtoul (
				arg, &err, 10); // try to convert the string arg to a long
			if (*err == '\0')
				arguments->level = level;
			else
				argp_failure (state, 1, 0, "Level must be an integer");
		}
	}
	else
		argp_failure (
			state, 1, 0,
			"Please set the -r flag first to specify a recursion level");
}

static void
set_folder_path (struct arguments *arguments, char *arg)
{
	arguments->folder_path = arg;
}

error_t
parse_opt (int key, char *arg, struct argp_state *state)
{
	struct arguments *arguments;

	/* Get the input argument that we passed to argp_parse*/
	arguments = state->input;
	switch (key)
	{
	case 'r':
		set_recursion (arguments);
		break;
	case 'l':
		set_level (arguments, arg, state);
		break;
	case 'p':
		set_folder_path (arguments, arg);
		break;
	case ARGP_KEY_ARG: // if its an argument not an option
		arguments->url = arg;
		break;
	case ARGP_KEY_END:
		printf ("%d\n", state->arg_num);
		// if (state->arg_num != 1) // the URL argument is missing
		// 	argp_failure (state, 1, 0, "Please specify an URL");
		break;
	default:
		return (ARGP_ERR_UNKNOWN);
	}
	return (0);
}

/* Our argp parser. */
static struct argp argp = { options, parse_opt, args_doc, doc, 0, 0, 0 };

int
main (int argc, char **argv)
{
	struct arguments arguments = { 0 };
	/* Default values. */
	arguments.level = 5;
	arguments.folder_path = "./data/";

	/* Parse our arguments; every option seen by parse_opt will
		be reflected in arguments. */
	argp_parse (&argp, argc, argv, 0, 0, &arguments);

	printf ("URL = %s\nRecursion = %s\nLevel = %ld\nfolder_path = %s\n",
			arguments.url, arguments.recursive ? "true" : "false",
			arguments.level, arguments.folder_path);

	return (0);
}
