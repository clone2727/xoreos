/* xoreos - A reimplementation of BioWare's Aurora engine
 *
 * xoreos is the legal property of its developers, whose names
 * can be found in the AUTHORS file distributed with this source
 * distribution.
 *
 * xoreos is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 3
 * of the License, or (at your option) any later version.
 *
 * xoreos is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with xoreos. If not, see <http://www.gnu.org/licenses/>.
 */

/** @file
 *  A list of files.
 */

#ifndef COMMON_FILELIST_H
#define COMMON_FILELIST_H

#include <list>
#include <string>

namespace Common {

/** A list of files. */
class FileList {
public:
	typedef std::list<std::string>::const_iterator const_iterator;

	FileList();
	FileList(const FileList &list);
	/** Construct a list with the contents of this directory. See addDirectory(). */
	FileList(const std::string &directory, int recurseDepth = 0);
	~FileList();

	FileList &operator=(const FileList &list);
	FileList &operator+=(const FileList &list);

	/** Clear the list. */
	void clear();

	/** Is the list empty? */
	bool empty() const;
	/** Return the number of files in the list. */
	size_t size() const;

	/** Sort this list alphabetically. */
	void sort(bool caseInsensitive);

	/** Express all files in this archive as relative to the given base path.
	 *  Files that do not match the base path will be removed from the list.
	 *  See also FilePath::relativize().
	 */
	void relativize(const std::string &basePath);

	/** Return a const_iterator pointing to the beginning of the list. */
	const_iterator begin() const;
	/** Return a const_iterator pointing past the end of the list. */
	const_iterator end() const;

	/** Add a directory to the list
	 *
	 *  @param  directory The directory to add.
	 *  @param  recurseDepth The number of levels to recurse into subdirectories. 0
	 *          for ignoring subdirectories, -1 for a limitless recursion.
	 *  @return true if the directory was successfully added to the list,
	 *          false otherwise.
	 */
	bool addDirectory(const std::string &directory, int recurseDepth = 0);

	/** Add subdirectories of a directory to the list.
	 *
	 *  @param  directory The directory to scan.
	 *  @return true if the subdirectories were successfully added to the list,
	 *          false otherwise.
	 */
	bool addSubDirectories(const std::string &directory);

	/** Add files ending with the given string into another FileList.
	 *
	 *  @param  str A file ending to match file names against.
	 *  @param  caseInsensitive Should the case of the file name be ignored?
	 *  @param  subList The FileList to where to add the matching files.
	 *  @return true if at least one matching file was found.
	 */
	bool getSubList(const std::string &str, bool caseInsensitive, FileList &subList) const;

	/** Add files matching the given regex into another FileList.
	 *
	 *  @param  glob A perl regular expression to match the file names against.
	 *  @param  caseInsensitive Should the case of the file name be ignored?
	 *  @param  subList The FileList to where to add the matching files.
	 *  @return true if at least one matching file was found.
	 */
	bool getSubListGlob(const std::string &glob, bool caseInsensitive, FileList &subList) const;

	/** Does the list contain at least one file ending with the given string?
	 *
	 *  @param  str A file ending to match file names against.
	 *  @param  caseInsensitive Should the case of the file name be ignored?
	 *  @return true if at least one matching file is found, false otherwise.
	 */
	bool contains(const std::string &str, bool caseInsensitive) const;

	/** Does the list contain at least one file matching the given regex?
	 *
	 *  @param  glob A perl regular expression to match the file names against.
	 *  @param  caseInsensitive Should the case of the file name be ignored?
	 *  @return true if at least one matching file is found, false otherwise.
	 */
	bool containsGlob(const std::string &glob, bool caseInsensitive) const;

	/** Find the first file ending with the given string.
	 *
	 *  @param  str A file ending to match file names against.
	 *  @param  caseInsensitive Should the case of the file name be ignored?
	 *  @return The path of the first matching file, or "" if such a file is not
	 *          in the list.
	 */
	std::string findFirst(const std::string &str, bool caseInsensitive) const;

	/** Find the first file matching the given regex.
	 *
	 *  @param  glob A perl regular expression to match the file names against.
	 *  @param  caseInsensitive Should the case of the file name be ignored?
	 *  @return The path of the first matching file, or "" if such a file is not
	 *          in the list.
	 */
	std::string findFirstGlob(const std::string &glob, bool caseInsensitive) const;

private:
	typedef std::list<std::string> Files;

	Files _files;
};

} // End of namespace Common

#endif // COMMON_FILELIST_H
