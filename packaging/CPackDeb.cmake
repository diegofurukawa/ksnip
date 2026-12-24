# Debian package that replaces the ksnip package of the distribution.
set(CPACK_GENERATOR DEB)
set(CPACK_PACKAGE_NAME "ksnip")
set(CPACK_PACKAGE_VENDOR "diegofurukawa")
set(CPACK_PACKAGE_CONTACT "diegofurukawa <53219860+diegofurukawa@users.noreply.github.com>")
set(CPACK_PACKAGE_HOMEPAGE_URL "https://github.com/diegofurukawa/ksnip")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Screenshot tool with annotation features (modified version)")
set(CPACK_DEBIAN_PACKAGE_DESCRIPTION
"Takes screenshots, keeps them in tabs and lets you annotate them before saving.
This is a modified version of ksnip and not a package of the original project.")

# A hyphen would start the Debian revision. With a plus sign the version is newer
# than the same version of the distribution.
if (VERSION_SUFIX)
	set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}+${VERSION_SUFIX}")
else()
	set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
endif()

set(CPACK_DEBIAN_FILE_NAME DEB-DEFAULT)
set(CPACK_DEBIAN_PACKAGE_SECTION "graphics")
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
set(CPACK_DEBIAN_PACKAGE_RECOMMENDS "xdg-desktop-portal")
set(CPACK_STRIP_FILES ON)

# The translation directories are absolute paths
set(CPACK_SET_DESTDIR ON)
set(CPACK_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

install(FILES "${CMAKE_SOURCE_DIR}/packaging/copyright" DESTINATION "${CMAKE_INSTALL_DATAROOTDIR}/doc/ksnip")

include(CPack)
