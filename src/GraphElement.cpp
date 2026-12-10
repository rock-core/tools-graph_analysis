#include "GraphElement.hpp"
#include <limits>
#include <sstream>
#include <boost/lexical_cast.hpp>
#include <mutex>

namespace graph_analysis {

boost::uuids::random_generator GraphElement::msUuidGenerator;
std::map<GraphElementUuid, function<GraphElement::Ptr()> > GraphElement::msGraphElements;

namespace utils {
// Guards the process-wide uuid generator and graph element registry, which
// are used whenever a graph element is created or destroyed
std::mutex& registryMutex()
{
    static std::mutex mutex;
    return mutex;
}
} // end namespace utils

GraphElement::GraphElement(const std::string& label)
    : mLabel(label)
{
    std::lock_guard<std::mutex> lock(utils::registryMutex());
    mUuid = msUuidGenerator();
    msGraphElements[mUuid] = bind(&GraphElement::getSharedFromThis,this);
}

GraphElement::~GraphElement()
{
    std::lock_guard<std::mutex> lock(utils::registryMutex());
    msGraphElements.erase(mUuid);
}

/**
 * Get id of this element within a given graph
 */
GraphElementId GraphElement::getId(GraphId graphId) const
{
    GraphElementMap::const_iterator cit = mGraphElementMap.find(graphId);
    if( cit != mGraphElementMap.end())
    {
        return cit->second;
    }

    std::stringstream ss;
    ss << "GraphElement: this graph element '" << toString() << "' is not part of the given graph (id:" << graphId << ")";
    throw std::runtime_error(ss.str());
}


GraphElement::Ptr GraphElement::fromUuid(const GraphElementUuid& uuid)
{
    function<GraphElement::Ptr()> getter;
    {
        std::lock_guard<std::mutex> lock(utils::registryMutex());
        std::map<GraphElementUuid, function<GraphElement::Ptr()> >::iterator it = msGraphElements.find(uuid);
        if(it != msGraphElements.end())
        {
            getter = it->second;
        }
    }
    if(getter)
    {
        return getter();
    } else {
        std::stringstream ss;
        ss << uuid;
        throw std::invalid_argument("graph_analysis::GraphElement::fromUuid:"
                " could not find graph element with uuid: '" + ss.str() + "'");
    }
}

GraphIdList GraphElement::getGraphAssociations() const
{
    GraphIdList graphList;
    GraphElementMap::const_iterator cit = mGraphElementMap.begin();
    for(; cit != mGraphElementMap.end(); ++cit)
    {
        graphList.push_back(cit->first);
    }

    return graphList;
}

std::string GraphElement::toPrefixedString(GraphId graph) const
{
    std::stringstream ss;
    ss << getId(graph);
    ss << ": ";
    ss << toString();
    return ss.str();
}

void GraphElement::setUuid(const std::string& uuid)
{
    mUuid = boost::lexical_cast<GraphElementUuid>(uuid);
}

}
