#include "BuildConfig.h"
#include "Utils.h"

using namespace yabs;

BuildConfig::BuildConfig(const std::string& name) 
    : id(dependency_graph.size()), name(name),
    language_version(), src_dirs(), include_dirs(), lib_dirs(),
    output_type(), output_name(), output_dir(), preferred_compiler()
{
    dependency_graph.push_back(DependencyNode{this, {}});
    print_info("NAME IS: ", this->name);
}

const std::string& BuildConfig::get_name() const {
    print_info("NAME IN GETTER IS: ", name);
    return name;
}

void BuildConfig::add_dependency(const BuildConfig* unit) {
    dependency_graph[id].dependencies.push_back(unit->id);
}
