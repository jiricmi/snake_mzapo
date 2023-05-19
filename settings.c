//
// Created by jiricmi1 on 5/19/23.
//

#include "settings.h"
#include <stdlib.h>
#include <stdio.h>

void free_settings (struct settings *settings)
{
  free (settings);
}

struct settings *create_settings ()
{
  struct settings *settings = malloc (sizeof (struct settings));
  if (settings == NULL)
    {
      fprintf (stderr, "Error: malloc failed\n");
      exit (1);
    }
  settings->difficulty = 0;
  settings->gamemode = 0;
  settings->map = 0;
  return settings;
}
