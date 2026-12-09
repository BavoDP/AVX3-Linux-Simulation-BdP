## makeTag
##
## Command-line utility to tag a component group.
## The current directory must be a working copy of
## a HamJet style component group, and MUST be the top level of
## either "trunk" or a specific branch (e.g. "branches/1.0")
##
## Will peg any unpegged externals in the directories specified in "external_directories"
## (currently "Platform" and "BuildTools" to the HEAD revision for that external
##

import subprocess
import tempfile
import os, sys, shutil, stat

external_directories = ['Platform', 'BuildTools', 'Applications']

def get_info(url=""):
    """ Get the svn info for the given url, which can be an svn
    repository or a local path. The result is returned as a dictionary."""

    info = { x[0] : x[2].strip() for x in [ item.partition(':') for item in subprocess.check_output(["svn", "info", url], universal_newlines=True).splitlines() if len(item) ] }
    return info


def get_pegged_externals(url):
    """ For a given url, fill new_externals with a dictionary of strings corresponding to the
        svn:externals property for the externaled directories with any previously unpegged
        externals pegged to the HEAD. Returns True if there was at leats one unpegged external. """

    needs_pegging = False
    new_externals = {}
    repo_directories = subprocess.check_output(["svn", "ls", url], universal_newlines=True)

    for d in external_directories:

        if not d+"/" in repo_directories:
            print("Directory {0} does not exist in repository".format(d))
            continue

        properties = subprocess.check_output(["svn", "proplist", "{0}/{1}".format(url, d)], universal_newlines=True)
        if not 'svn:externals' in properties:
            print("Directory {0} does not have any externals".format(d))
            continue
        externals = [ l.split(' ') for l in subprocess.check_output(["svn", "propget", "svn:externals", "{0}/{1}".format(url, d)], universal_newlines=True).splitlines() if len(l) ]

        for external in externals:
            # external will be either:
            # ['-r', <revision>, '<url>', '<name>']
            # ['<url>', '<name>']
            # where <url> may or may not have an '@<peg>' on the end
            if not '-r' in external[0] :
                if not "@" in external[0]:
                    # Not already pegged. Figure out the HEAD revision and peg to that
                    external_info = get_info(external[0])
                    # Use 'Revision' not 'Last Changed Rev' as the latter doesn't include copies,
                    # so may be before the branch was created
                    head = external_info['Revision']
                    external[0] += "@"+head
                    needs_pegging = True
                    print('Will peg {0} external "{1}" to {2}'.format(d, external[-1], head))
                else:
                    # Already pegged
                    pass
            else:
                if not "@" in external[2]:
                    # Already has an operative set but no peg.
                    # Add a peg to this just to be safe.
                    external[2] += "@"+external[1]
                    needs_pegging = True
                    print('Will peg {0} external "{1}" to {2}'.format(d, external[-1], external[1]))
                else:
                    # Already pegged
                    pass

        externals_str = '\n'.join([ ' '.join(ext) for ext in externals ])
        new_externals[d] = externals_str

    return (needs_pegging, new_externals)

def get_repo_url():
    """ Get the repository URL for the current directory """
    try:
        info = get_info(os.getcwd())
    except Exception as e:
        print("Unable to get or parse svn info")
        print(str(e))
        return
    try:
        url = info['URL']
    except KeyError:
        print("svn info is missing a URL!")
        return
    return url

def on_rm_error( func, path, exc_info):
    # path contains the path of the file that couldn't be removed
    # let's just assume that it's read-only and unlink it.
    os.chmod( path, stat.S_IWRITE )
    os.unlink( path )

def make_tag(url, tag_name, tag_message, dry_run=False):
    """ Make a tag from a given repository url. The url should be the top level
        of either the trunk or specific branch (e.g. branches/1.0/)"""

    # Check that we are in the top level of either the trunk or a specific
    # branch, and figure out the url for the <component>/tags/ directory.
    if url.endswith('/'):
        # This makes the code below a little simpler
        url = url[:-1]
    if "/trunk" in url:
        components = url.split('/')
        if not components[-1].startswith('trunk'):
            print("Error: url does not look like the top level of a component-group: {0}".format(url))
            return
        components[-1] = 'tags'
        tag_dir_url = '/'.join(components) + '/'
    elif "/devbranches/" in url:
        split_url = url.partition('/devbranches/')
        if len(split_url) <= 2 or len(split_url[2].split('/')) != 1:
            print("Error: url does not look like the top level of a component-group: {0}".format(url))
            return
        tag_dir_url = split_url[0] + '/devtags/' + split_url[2] + '/'
    elif "/branches/" in url:
        split_url = url.partition('/branches/')
        if len(split_url) <= 2 or len(split_url[2].split('/')) != 1:
            print("Error: url does not look like the top level of a component-group: {0}".format(url))
            return
        tag_dir_url = split_url[0] + '/tags/'
    else:
        print("Error: Working directory is not a trunk, devbranch or branch")
        return
    tag_url = tag_dir_url + tag_name

    # Check that the tag doesn't already exist
    existing_tags = subprocess.check_output(["svn", "ls", tag_dir_url], universal_newlines=True)

    ## PENDING - Automatically create and check in directories for devtags
    
    if tag_name in existing_tags:
        print("Error: Tag {0} already exists in {1}".format(tag_name, tag_dir_url))
        return

    # Grab the existing externals, and figure out the new externals
    # property string with everything pegged
    # PENDING - if/when we upgrade to svn >= 1.9, we can probably use
    # the --pin-externals argument to "svn copy" instead of doing it by hand
    needs_pegging, new_externals = get_pegged_externals(url)

    # Do the copy
    message = "### TAGGED ### Created tag {0}".format(tag_name)
    if tag_message != "" and tag_message is not None:
        message += ": "+tag_message
    cmd = ['svn', 'copy', url, tag_url, '-m', message]
    if dry_run:
        print(cmd)
        # This is as far as we can go on a dry run!
        return
    else:
        subprocess.check_call(cmd)

    # Now fix the externals
    if needs_pegging:
        try:
            tmp_dir = tempfile.mkdtemp()
            tag_dir = os.path.join(tmp_dir, tag_name)
            subprocess.check_call(['svn', 'co', tag_url], cwd=tmp_dir)
            for directory, external_str in new_externals.items():
                file_name = os.path.join(tag_dir, "{0}_externals.txt".format(directory))
                with open(file_name, 'w') as f:
                    f.write(external_str)
                    f.close()
                subprocess.check_call(['svn', 'propset', 'svn:externals', directory, '-F', file_name], cwd=tag_dir)
            ci_cmd = ['svn', 'commit', '-m', "One-Click-Ship auto commit: changed externals on {0} to fixed revision.".format(tag_name)]
            subprocess.check_call(ci_cmd, cwd=tag_dir)
        finally:
            try:
                print(tmp_dir)
                shutil.rmtree(tmp_dir, onerror = on_rm_error )
            except Exception as e:
                print("The following exception occurred while removing temporary directories:")
                print(e)
                print("The tag has most likely been correctly created, but you may wish to remove {0} at your leisure.".format(tmp_dir))

    else:
        print("No externals need pegging")

def make_tag_name(major, minor, buildnumber, patch, stage):
    # PENDING - should use stuff from HJIdentity to do this
    if stage == "Release":
        stage_postfix = "";
    elif stage == "ReleaseCandidate":
        stage_postfix =  "-RC";
    elif stage == "Beta":
        stage_postfix =  "-BETA";
    elif stage == "InDevelopment":
        stage_postfix =  "-DEV";
    else:
        stage_postfix =  "-???"

    tag_name = "{0}.{1}.{2}.{3}{4}".format(major, minor, buildnumber, patch, stage_postfix)

    return tag_name

def make_package_tag_name(set, buildnumber, stage, patch =None ):
    # PENDING - should use stuff from HJIdentity to do this
    if stage == "Release":
        stage_postfix = "";
    elif stage == "ReleaseCandidate":
        stage_postfix =  "-RC";
    elif stage == "Beta":
        stage_postfix =  "-BETA";
    elif stage == "InDevelopment":
        stage_postfix =  "-DEV";
    else:
        stage_postfix =  "-???"

    if patch is not None:
        tag_name = "{0}.{1}.{2}{3}".format(set, buildnumber, patch, stage_postfix)
    else:
        tag_name = "{0}.{1}{2}".format(set, buildnumber, stage_postfix)

    return tag_name

def printUsageAndExit():
    print("Usage: make_tag.py [-p] <major> <minor> <buildnumber> <patch> <stage> <commit message>")
    print("   OR: make_tag.py [-p] <set> <buildnumber> [patch] <stage> <commit message>")
    print("")
    print(" Note that \"stage\" must match the VersionStage enum entry, e.g. one of:")
    print(" [ \"Release\", \"ReleaseCandidate\", \"Beta\", \"InDevelopment\"")
    print(" The build number will be given to the Tag. It is up to you to add 1 to the latest build number,")
    print(" or pass the latest build number in with -p as the first argument, in which case we will add 1 internally.")
    sys.exit(1)

if __name__ == "__main__":
    args = sys.argv.copy()
    if len(args) < 2:
        printUsageAndExit()
    addToBuildNumber = 0
    if args[1] == "-p":
        addToBuildNumber = 1
        args.pop(0)

    if len(args) < 5 or len(args) > 7:
        printUsageAndExit()
    else:
        url = get_repo_url()
        # FIVE or SIX arguments means it's a PACKAGE - 7 means it's not
        isPackage = len(args) <= 6

        if isPackage:
            set = args[1]
            buildnumber = int(args[2]) + addToBuildNumber
            if len(args) == 5:
                patch = ""
            else:
                patch = args[3]
            stage = args[-2]
            message = args[-1]

            if set == "" or buildnumber == "" or stage == "":
                print("Unable to create tag as version not fully specified")
                print("set = {}, buildnumber = {}, stage = {}".format(set, buildnumber, stage))
                sys.exit(1)
            if patch == "":
                patch = None
        else:
            major = args[1]
            minor = args[2]
            buildnumber = int(args[3]) + addToBuildNumber
            patch = args[4]
            stage = args[5]
            message = args[6]

            if major == "" or minor == "" or buildnumber == "" or stage == "" or patch =="":
                print("Unable to create tag as version not fully specified")
                print("major = {}, minor = {}, buildnumber = {}, patch = {}, stage = {}".format(major, minor, buildnumber, patch, stage))
                sys.exit(1)

        if isPackage:
            tag_name = make_package_tag_name(set, buildnumber, stage, patch)
        else:
            tag_name = make_tag_name(major, minor, buildnumber, patch, stage)

        print("Attempting to create tag {0} from {1} with message {2}".format(tag_name, url, message))

        make_tag(url, tag_name, message)
